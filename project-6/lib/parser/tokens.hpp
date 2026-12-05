#pragma once

#include <iostream>
#include <optional>
#include <string_view>
#include "tokenizer.hpp"

namespace chardefs {
  bool is_letter_char(char character);
  bool is_whitespace_char(char character);
  bool is_digit_char(char character);
  bool is_decimal_dot_char(char character);
  bool is_newline(char character);
}

template<typename T, bool (*F)(char), bool append = true>
struct BoolSingleToken {
  char character;

  static std::optional<ReadResult<T>> try_read(
    std::string_view string,
    std::size_t start_index
  ) {
    if (!F(string[start_index])) {
      return std::nullopt;
    }

    return ReadResult<T>{
      .token = T{string[start_index]},
      .consumed_count = 1,
      .append_token = append,
    };
  }

  void print() const { std::cout << character << '\n'; }
};

template<typename T, bool (*F)(char), bool append = true>
struct BoolRunToken {
  std::string_view text;

  static std::optional<ReadResult<T>> try_read(
    std::string_view string,
    std::size_t start_index
  ) {
    std::size_t index{start_index};
    for (; index < string.length(); index++) {
      const char digit{string[index]};

      if (!F(digit)) {
        break;
      }
    }

    const size_t digit_count{index - start_index};

    if (digit_count == 0) {
      return std::nullopt;
    }

    return ReadResult<T>{
      .token = T{string.substr(start_index, digit_count)},
      .consumed_count = digit_count,
      .append_token = append,
    };
  }

  void print() const { std::cout << text << '\n'; }
};

struct TextToken : BoolRunToken<TextToken, chardefs::is_letter_char> {};

struct WhitespaceToken
    : BoolRunToken<WhitespaceToken, chardefs::is_whitespace_char, false> {};

struct NewLineToken
    : BoolSingleToken<NewLineToken, chardefs::is_newline, true> {};

struct IntToken : BoolRunToken<IntToken, chardefs::is_digit_char> {
  std::optional<int> to_number() const;
};

struct DecimalToken {
  std::string_view text;

  static std::optional<ReadResult<DecimalToken>> try_read(
    std::string_view string,
    std::size_t start_index
  );

  std::optional<double> to_number() const;

  void print() const { std::cout << text << '\n'; }
};
