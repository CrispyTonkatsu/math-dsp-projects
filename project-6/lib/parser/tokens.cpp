#include "tokens.hpp"

bool chardefs::is_letter_char(char character) {
  return (character >= 64 && character <= 90)
      || (character >= 97 && character <= 122) || character == '.'
      || character == '_';
}

bool chardefs::is_whitespace_char(char character) { return character == ' '; }

bool chardefs::is_digit_char(char character) { return std::isdigit(character); }

bool chardefs::is_decimal_dot_char(char character) { return character == '.'; }

bool chardefs::is_newline(char character) { return character == '\n'; }

std::optional<int> IntToken::to_number() const {
  if (text.size() == 0) {
    std::cout
      << "[Parser:Number] Corrupt number, text should never be of size 0"
      << std::endl;
    return std::nullopt;
  }
  try {
    double number{std::stod(text.data())};
    return number;

  } catch (std::exception& e) {
    std::cout << "[Parser:Number] Invalid number " << text << std::endl;
    return std::nullopt;
  }
}

std::optional<ReadResult<DecimalToken>> DecimalToken::try_read(
  std::string_view string,
  std::size_t start_index
) {
  std::size_t decimal_point_count{0};

  std::size_t index{start_index};
  for (; index < string.length(); index++) {
    const char digit{string[index]};

    if (!(chardefs::is_digit_char(digit)
          || chardefs::is_decimal_dot_char(digit))) {
      break;
    }

    if (chardefs::is_decimal_dot_char(digit)) {
      decimal_point_count++;
    }
  }

  const size_t digit_count{index - start_index};

  if (decimal_point_count != 1) {
    return std::nullopt;
  }

  if (digit_count == 0) {
    return std::nullopt;
  }

  return ReadResult<DecimalToken>{
    .token = DecimalToken{string.substr(start_index, digit_count)},
    .consumed_count = digit_count,
    .append_token = true,
  };
}

std::optional<double> DecimalToken::to_number() const {
  if (text.size() == 0) {
    std::cout
      << "[Parser:Number] Corrupt number, text should never be of size 0"
      << std::endl;
    return std::nullopt;
  }
  try {
    double number{std::stod(text.data())};
    return number;

  } catch (std::exception& e) {
    std::cout << "[Parser:Number] Invalid number " << text << std::endl;
    return std::nullopt;
  }
}
