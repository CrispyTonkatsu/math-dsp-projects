#pragma once

#include <concepts>
#include <optional>
#include <variant>
#include <vector>
#include "tokens.hpp"

template<typename TokenType>
class TokenCursor {
  std::size_t position{0};
  const std::vector<TokenType>& tokens;

  using TokenList = std::vector<TokenType>;

public:

  TokenCursor(const TokenList& tokens): tokens(tokens) {};

  std::size_t get_position() const { return position; }

  void restore(std::size_t new_position) { position = new_position; }

  void consume() { position++; }

  bool is_end() const { return position >= tokens.size(); }

  template<typename T>
  const T* peek() const {
    if (is_end()) {
      return nullptr;
    }

    if (!std::holds_alternative<T>(tokens[position])) {
      return nullptr;
    }

    return &std::get<T>(tokens[position]);
  }
};

template<typename TokenType, typename T, typename F>
class Parser {
  F parser_fn;

public:

  using token_type = TokenType;
  using return_type = T;

  explicit Parser(F fn): parser_fn(std::move(fn)) {}

  std::optional<T> parse(TokenCursor<TokenType>& cursor) const {
    return parser_fn(cursor);
  }
};

template<typename TokenType, typename T, typename F>
static auto make_parser(F fn) {
  return Parser<TokenType, T, F>(std::move(fn));
}

template<typename P1, typename P2>
auto sequence(const P1& p1, const P2& p2) {
  using TI1 = typename P1::token_type;
  using TI2 = typename P2::token_type;
  static_assert(std::same_as<TI1, TI2>, "They must be the same token type.");
  using TokenType = TI1;

  using TO1 = typename P1::return_type;
  using TO2 = typename P2::return_type;

  return make_parser<TokenType, std::pair<TO1, TO2>>(
    [p1,
     p2](TokenCursor<TokenType>& cursor) -> std::optional<std::pair<TO1, TO2>> {
      const std::size_t checkpoint{cursor.get_position()};

      auto res1{p1.parse(cursor)};
      if (!res1) {
        cursor.restore(checkpoint);
        return std::nullopt;
      }

      auto res2{p2.parse(cursor)};
      if (!res2) {
        cursor.restore(checkpoint);
        return std::nullopt;
      }

      return std::make_pair(*res1, *res2);
    }
  );
}

template<typename P>
auto optional(const P& parser) {
  using TokenType = typename P::token_type;
  using T = typename P::return_type;

  return make_parser<TokenType, std::optional<T>>(
    [parser](
      TokenCursor<TokenType>& cursor
    ) -> std::optional<std::optional<T>> {
      std::size_t checkpoint{cursor.get_position()};

      auto result{parser.parse(cursor)};
      if (result) {
        return result;
      }

      cursor.restore(checkpoint);

      return std::optional<T>(std::nullopt);
    }
  );
}

template<typename P, typename F>
auto map(const P& parser, F mapper) {
  using TokenType = typename P::token_type;
  using OldT = typename P::return_type;

  using NewT = std::invoke_result_t<F, OldT>;

  return make_parser<TokenType, NewT>(
    [parser, mapper](TokenCursor<TokenType>& cursor) -> std::optional<NewT> {
      auto result{parser.parse(cursor)};

      if (!result) {
        return std::nullopt;
      }

      return mapper(*result);
    }
  );
}

template<typename P1, typename P2>
auto alt(const P1& p1, const P2& p2) {
  using TI1 = typename P1::token_type;
  using TI2 = typename P2::token_type;
  static_assert(std::same_as<TI1, TI2>, "They must be the same token type.");
  using TokenType = TI1;

  using T = typename P1::return_type;
  static_assert(
    std::is_same_v<T, typename P2::return_type>,
    "alts must both return the same type"
  );

  return make_parser<TokenType, T>(
    [p1, p2](TokenCursor<TokenType>& cursor) -> std::optional<T> {
      std::size_t checkpoint{cursor.get_position()};

      auto res1{p1.parse(cursor)};
      if (res1) {
        return *res1;
      }

      cursor.restore(checkpoint);

      auto res2{p2.parse(cursor)};
      if (res2) {
        return *res2;
      }

      cursor.restore(checkpoint);

      return std::nullopt;
    }
  );
}

template<typename TokenVariant>
auto match_int() {
  return make_parser<TokenVariant, int>(
    [](TokenCursor<TokenVariant>& cursor) -> std::optional<int> {
      const IntToken* token{cursor.template peek<IntToken>()};
      if (!token) {
        return std::nullopt;
      }

      const std::optional<int> int_opt{token->to_number()};
      if (!int_opt.has_value()) {
        return std::nullopt;
      }

      cursor.consume();
      return int_opt.value();
    }
  );
}

template<typename TokenVariant>
auto match_decimal() {
  return make_parser<TokenVariant, double>(
    [](TokenCursor<TokenVariant>& cursor) -> std::optional<double> {
      const DecimalToken* token{cursor.template peek<DecimalToken>()};
      if (!token) {
        return std::nullopt;
      }

      const std::optional<double> double_opt{token->to_number()};
      if (!double_opt.has_value()) {
        return std::nullopt;
      }

      cursor.consume();
      return double_opt.value();
    }
  );
}

template<typename TokenVariant>
auto match_text() {
  return make_parser<TokenVariant, std::string>(
    [](TokenCursor<TokenVariant>& cursor) -> std::optional<std::string> {
      const TextToken* token{cursor.template peek<TextToken>()};
      if (!token) {
        return std::nullopt;
      }

      cursor.consume();
      const std::string output(token->text.begin(), token->text.end());
      return output;
    }
  );
}
