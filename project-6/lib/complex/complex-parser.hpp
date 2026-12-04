#pragma once

#include <optional>
#include "complex.hpp"

auto match_number();
auto match_op(char character);
auto match_i();

auto match_sign();
auto match_signed_number();
auto match_imaginary_number();

auto match_a();
auto match_bi();
auto match_a_bi();
auto match_bi_a();

auto match_complex();

std::optional<Complex> parse_cartesian(std::string_view string);
