#include "tokens.hpp"

bool chardefs::is_letter_char(char character) {
  return std::isalpha(character);
}

bool chardefs::is_whitespace_char(char character) { return character == ' '; }

bool chardefs::is_digit_char(char character) { return std::isdigit(character); }

bool chardefs::is_decimal_char(char character) {
  return is_digit_char(character) || character == '.';
}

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
