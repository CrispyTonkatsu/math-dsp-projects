#pragma once

#include "tokens.hpp"

namespace chardefs {
  bool is_sign_char(char character);
  bool is_imaginary_char(char character);
}

struct SignToken : BoolSingleToken<SignToken, chardefs::is_sign_char> {};

struct ImaginaryToken
    : BoolSingleToken<ImaginaryToken, chardefs::is_imaginary_char> {};
