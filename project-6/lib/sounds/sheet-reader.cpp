#include <cmath>
#include <iostream>
#include <optional>
#include <ostream>

#include "sheet-reader.hpp"
#include "parser.hpp"
#include "utils.hpp"

bool chardefs::is_pitch_class(char character) {
  return character >= 'A' && character <= 'G';
}

bool chardefs::is_accidental(char character) {
  return character == 'b' || character == '#';
}

bool chardefs::is_separator(char character) { return character == ','; }

bool chardefs::is_fraction(char character) { return character == '/'; }

auto match_pitch_class() {
  return make_parser<KeyTokenVariant, int>(
    [](TokenCursor<KeyTokenVariant>& cursor) -> std::optional<int> {
      const PitchClassToken* token{cursor.peek<PitchClassToken>()};
      if (!token) {
        return std::nullopt;
      }

      switch (token->character) {
        case 'C': cursor.consume(); return 0;
        case 'D': cursor.consume(); return 2;
        case 'E': cursor.consume(); return 4;
        case 'F': cursor.consume(); return 5;
        case 'G': cursor.consume(); return 7;
        case 'A': cursor.consume(); return 9;
        case 'B': cursor.consume(); return 11;
      }

      return std::nullopt;
    }
  );
};

auto match_accidental() {
  return make_parser<KeyTokenVariant, int>(
    [](TokenCursor<KeyTokenVariant>& cursor) -> std::optional<int> {
      const AccidentalToken* token{cursor.peek<AccidentalToken>()};
      if (!token) {
        return std::nullopt;
      }

      switch (token->character) {
        case '#': cursor.consume(); return 1;
        case 'b': cursor.consume(); return -1;
      }

      return std::nullopt;
    }
  );
}

auto match_octave() {
  return make_parser<KeyTokenVariant, int>(
    [](TokenCursor<KeyTokenVariant>& cursor) -> std::optional<int> {
      const IntToken* token{cursor.peek<IntToken>()};
      if (!token) {
        return std::nullopt;
      }

      std::optional<int> number_opt{token->to_number()};
      if (!number_opt.has_value()) {
        return std::nullopt;
      }

      cursor.consume();
      return number_opt.value();
    }
  );
}

auto match_separator() {
  return make_parser<KeyTokenVariant, char>(
    [](TokenCursor<KeyTokenVariant>& cursor) -> std::optional<char> {
      const SeparatorToken* token{cursor.peek<SeparatorToken>()};
      if (!token) {
        return std::nullopt;
      }

      cursor.consume();
      return token->character;
    }
  );
}

auto match_fraction_token() {
  return make_parser<KeyTokenVariant, char>(
    [](TokenCursor<KeyTokenVariant>& cursor) -> std::optional<char> {
      const FractionToken* token{cursor.peek<FractionToken>()};
      if (!token) {
        return std::nullopt;
      }

      cursor.consume();
      return token->character;
    }
  );
}

auto match_frequency() {
  return map(
    sequence(
      match_pitch_class(),
      sequence(optional(match_accidental()), match_octave())
    ),
    [](const std::pair<int, std::pair<std::optional<int>, int>>& details)
      -> double {
      const auto& [semitone, etc] = details;
      const auto& [modifier, octave] = etc;

      const int midi{12 * (octave + 1) + semitone + modifier.value_or(0)};

      return 440.0 * std::pow(2.0, (midi - 69.0) / 12.0);
    }
  );
}

auto match_fraction() {
  return map(
    sequence(
      match_int<KeyTokenVariant>(),
      sequence(match_fraction_token(), match_int<KeyTokenVariant>())
    ),
    [](const std::pair<int, std::pair<char, int>>& value) {
      return std::make_pair(value.first, value.second.second);
    }
  );
}

auto match_separated_decimal() {
  return map(
    sequence(
      match_separator(),
      alt(
        map(
          match_fraction(),
          [](const std::pair<int, int>& value) {
            return static_cast<double>(value.first)
                 / static_cast<double>(value.second);
          }
        ),
        alt(
          map(
            match_int<KeyTokenVariant>(),
            [](const int& value) { return static_cast<double>(value); }
          ),
          match_decimal<KeyTokenVariant>()
        )
      )
    ),
    [](const std::pair<char, double>& details) -> double {
      return details.second;
    }
  );
}

auto match_note_data() {
  return map(
    sequence(
      match_frequency(),
      sequence(match_separated_decimal(), match_separated_decimal())
    ),
    [](const std::pair<double, std::pair<double, double>>& details)
      -> NoteData {
      const double freq{details.first};
      const double duration{details.second.first};
      const double intensity{details.second.second};

      return NoteData{freq, duration, intensity};
    }
  );
}

std::optional<NoteData> read_note(std::string_view string) {
  std::optional<KeyTokenList> tokens_opt{
    KeyTokenizer::tokenize(string),
  };

  if (!tokens_opt.has_value()) {
    return std::nullopt;
  }

  TokenCursor cursor{tokens_opt.value()};

  const std::optional<NoteData> val{match_note_data().parse(cursor)};
  if (!cursor.is_end()) {
    std::cerr << "[NoteDataParser] Error encountered " << cursor.get_position()
              << std::endl;
    return std::nullopt;
  }

  return val;
}

std::optional<std::vector<NoteData>> read_song(std::string_view file_path) {
  return read_file<NoteData, read_note>(file_path, std::nullopt);
}
