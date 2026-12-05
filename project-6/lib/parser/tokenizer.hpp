#pragma once

#include <array>
#include <concepts>
#include <cstddef>
#include <iostream>
#include <optional>
#include <string_view>
#include <utility>
#include <variant>
#include <vector>

template<typename T>
struct ReadResult {
  T token;
  std::size_t consumed_count{0};
  bool append_token{true};
};

template<typename T> concept TokenType = requires() {
  {
    T::try_read(std::declval<std::string_view>(), std::declval<std::size_t>())
  } -> std::same_as<std::optional<ReadResult<T>>>;
};

template<TokenType... Ts>
struct Tokenizer {
  using TokenVariant = std::variant<Ts...>;
  using TokenList = std::vector<TokenVariant>;

  struct TokenResult {
    std::variant<Ts...> token;
    std::size_t consumed_count{0};
    bool append_token{true};

    template<typename T>
    static std::optional<TokenResult> from_read_result(
      std::optional<ReadResult<T>> read_result
    ) {
      if (!read_result.has_value()) {
        return std::nullopt;
      }

      return TokenResult{
        .token = std::move(read_result->token),
        .consumed_count = read_result->consumed_count,
        .append_token = read_result->append_token,
      };
    }
  };

  using TokenizerFunc = std::optional<TokenResult> (*)(
    std::string_view string,
    std::size_t start_index
  );

  static std::optional<TokenList> tokenize(std::string_view string) {
    TokenList output{};

    std::size_t index{0};
    const std::size_t length{string.length()};

    const std::array<TokenizerFunc, sizeof...(Ts)> tokenizers{
      +[](std::string_view string, std::size_t index) {
        return TokenResult::from_read_result(Ts::try_read(string, index));
      }...
    };

    while (index < length) {
      bool failed{true};
      for (TokenizerFunc tokenizer: tokenizers) {
        std::optional<TokenResult> result{tokenizer(string, index)};

        if (!result.has_value()) {
          continue;
        }

        if (result.value().append_token) {
          output.push_back(result.value().token);
        }

        index += result.value().consumed_count;

        failed = false;
        break;
      }

      if (failed) {
        std::cerr << "[Tokenizer] Invalid string:\n" << string << "\n"
                  << "Position: " << index << std::endl;
        return std::nullopt;
      }
    }

    return output;
  }
};
