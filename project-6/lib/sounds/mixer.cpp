#include "mixer.hpp"
#include <algorithm>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <optional>
#include <ostream>
#include <sstream>
#include <utility>
#include <vector>
#include "parser.hpp"
#include "sheet-reader.hpp"
#include "sounds.hpp"

auto match_newline() {
  return make_parser<MixerTokenVariant, char>(
    [](TokenCursor<MixerTokenVariant>& cursor) -> std::optional<char> {
      const auto* token{cursor.peek<NewLineToken>()};
      if (!token) {
        return std::nullopt;
      }

      cursor.consume();
      return token->character;
    }
  );
}

auto match_meta() {
  return map(
    sequence(
      match_text<MixerTokenVariant>(),
      sequence(match_int<MixerTokenVariant>(), match_newline())
    ),
    [](const auto& values) {
      return std::make_pair(values.first, values.second.first);
    }
  );
}

auto match_track() {
  return map(
    sequence(
      match_decimal<MixerTokenVariant>(),
      sequence(match_text<MixerTokenVariant>(), optional(match_newline()))
    ),
    [](const auto& values) {
      return std::make_pair(values.first, values.second.first);
    }
  );
}

auto match_mix() {
  return map(
    sequence(match_meta(), sequence(match_track(), match_track())),
    [](const auto& values) {
      const auto& [meta, tracks] = values;
      const auto& [track_a, track_b] = tracks;

      return Mix{
        .title = meta.first,
        .bpm = meta.second,
        .tracks = std::vector<Track>{
                                     Track{.track_path = track_a.second, .R = track_a.first},
                                     Track{.track_path = track_b.second, .R = track_b.first}
        }
      };
    }
  );
}

std::optional<Mix> read_mix(std::string_view file_path) {
  std::ifstream file{file_path.data()};
  if (!file.is_open()) {
    std::cerr << "Unable to find file: " << file_path << std::endl;
    return std::nullopt;
  }

  std::stringstream buffer;
  buffer << file.rdbuf();

  std::string contents{buffer.str()};

  const std::optional<MixerTokenList> tokens{
    MixerTokenizer::tokenize(contents)
  };
  if (!tokens.has_value()) {
    return std::nullopt;
  }

  TokenCursor<MixerTokenVariant> cursor{tokens.value()};
  const std::optional<Mix> mix_opt{match_mix().parse(cursor)};
  if (!mix_opt.has_value()) {
    return std::nullopt;
  }

  return mix_opt;
}

std::vector<Complex> play_mix(const Mix& mix, const std::size_t sample_rate) {
  std::vector<std::vector<Complex>> tracks;

  for (const Track& track: mix.tracks) {
    const std::optional<std::vector<NoteData>> notes{
      read_song(track.track_path)
    };

    if (!notes.has_value()) {
      std::cerr << "Unable to read file: " << track.track_path << std::endl;
      continue;
    }

    tracks.push_back(play_track(
      sample_rate,
      notes.value(),
      static_cast<double>(mix.bpm),
      track.R
    ));
  }

  if (tracks.size() == 0) {
    return {};
  }

  const std::size_t length{
    std::max_element(
      tracks.begin(),
      tracks.end(),
      [](const std::vector<Complex>& vec1, const std::vector<Complex>& vec2) {
        return vec1.size() > vec2.size();
      }
    )->size(),
  };

  std::vector<Complex> output{};
  output.resize(length);

  for (std::size_t i{0}; i < length; i++) {
    std::size_t added_samples{0};
    for (const std::vector<Complex>& track: tracks) {
      if (i >= track.size()) {
        break;
      }

      output[i] = output[i] + track[i];
      added_samples++;
    }

    output[i] = output[i] / added_samples;
  }

  return output;
}
