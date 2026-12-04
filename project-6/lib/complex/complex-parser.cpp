#include "complex-parser.hpp"

#include <optional>
#include <ostream>
#include <string_view>
#include "complex-tokenizer.hpp"
#include "parser.hpp"
#include "tokens.hpp"

auto match_number() {
  return make_parser<ComplexTokenVariant, double>(
    [](TokenCursor<ComplexTokenVariant>& cursor) -> std::optional<double> {
      const DecimalToken* token{cursor.peek<DecimalToken>()};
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

auto match_op(char character) {
  return make_parser<ComplexTokenVariant, char>(
    [character](
      TokenCursor<ComplexTokenVariant>& cursor
    ) -> std::optional<char> {
      const SignToken* token{cursor.peek<SignToken>()};
      if (!token) {
        return std::nullopt;
      }

      if (token->character != character) {
        return std::nullopt;
      }

      cursor.consume();
      return token->character;
    }
  );
}

auto match_i() {
  return make_parser<ComplexTokenVariant, char>(
    [](TokenCursor<ComplexTokenVariant>& cursor) -> std::optional<char> {
      const ImaginaryToken* token{cursor.peek<ImaginaryToken>()};
      if (!token) {
        return std::nullopt;
      }

      cursor.consume();
      return token->character;
    }
  );
}

auto match_sign() {
  return alt(
    map(match_op('+'), [](auto) { return 1.0; }),
    map(match_op('-'), [](auto) { return -1.0; })
  );
}

auto match_signed_number() {
  return map(
    sequence(optional(match_sign()), match_number()),
    [](const std::pair<std::optional<double>, double>& pair) {
      return pair.first.value_or(1.0) * pair.second;
    }
  );
}

auto match_signed_i() {
  return map(
    sequence(
      optional(match_sign()),
      sequence(optional(match_number()), match_i())
    ),
    [](
      const std::pair<
        std::optional<double>,
        std::pair<std::optional<double>, char>>& pair
    ) {
      return Complex::from_cartesian(
        0,
        pair.first.value_or(1.0) * pair.second.first.value_or(1.0)
      );
    }
  );
}

auto match_a() {
  return map(match_signed_number(), [](const double& value) {
    return Complex::from_cartesian(value, 0);
  });
}

auto match_bi() { return match_signed_i(); }

auto match_a_bi() {
  return map(             //
      sequence(match_a(), //
               map(sequence(match_sign(), match_bi()),
                   [](const std::pair<double, Complex> &value) {
                     return value.first * value.second;
                   })),
      [](const std::pair<Complex, Complex> &value) {
        return value.first + value.second;
      });
}

auto match_bi_a() {
  return map(              //
      sequence(match_bi(), //
               map(sequence(match_sign(), match_a()),
                   [](const std::pair<double, Complex> &value) {
                     return value.first * value.second;
                   })),
      [](const std::pair<Complex, Complex> &value) {
        return value.first + value.second;
      });
}

auto match_complex() {
  return alt(alt(match_a_bi(), match_bi_a()), alt(match_bi(), match_a()));
}

std::optional<Complex> parse_cartesian(std::string_view string) {
  std::optional<ComplexTokenList> tokens_opt{
    ComplexTokenizer::tokenize(string),
  };

  if (!tokens_opt.has_value()) {
    return std::nullopt;
  }

  TokenCursor cursor{tokens_opt.value()};

  const std::optional<Complex> val{match_complex().parse(cursor)};
  if (!cursor.is_end()) {
    std::cerr << "[ComplexParser] Complex number has additional terms"
              << std::endl;
    return std::nullopt;
  }

  return val;
}
