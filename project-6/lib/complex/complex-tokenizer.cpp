#include "complex-tokenizer.hpp"

bool chardefs::is_sign_char(char character) {
  return character == '+' || character == '-';
}

bool chardefs::is_imaginary_char(char character) { return character == 'i'; }
