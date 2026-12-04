#pragma once

#include <optional>
#include <string_view>
#include "tokens.hpp"

struct NoteData {
  double frequency;
  double duration;
  double intensity;
};

namespace chardefs {
  bool is_pitch_class(char character);
  bool is_accidental(char character);
  bool is_separator(char character);
  bool is_fraction(char character);
}

struct PitchClassToken
    : BoolSingleToken<PitchClassToken, chardefs::is_pitch_class> {};

struct AccidentalToken
    : BoolSingleToken<AccidentalToken, chardefs::is_accidental> {};

struct SeparatorToken
    : BoolSingleToken<SeparatorToken, chardefs::is_separator> {};

struct FractionToken : BoolSingleToken<FractionToken, chardefs::is_fraction> {};

using KeyTokenizer = Tokenizer<
  WhitespaceToken,
  PitchClassToken,
  AccidentalToken,
  DecimalToken,
  IntToken,
  FractionToken,
  SeparatorToken>;

using KeyTokenVariant = typename KeyTokenizer::TokenVariant;

using KeyTokenList = std::vector<KeyTokenVariant>;

auto match_pitch_class();
auto match_accidental();
auto match_octave();
auto match_separator();
auto match_fraction_token();

auto match_frequency();
auto match_fraction();
auto match_separated_decimal();
auto match_note_data();

std::optional<NoteData> read_note(std::string_view string);
std::optional<std::vector<NoteData>> read_song(std::string_view file_path);
