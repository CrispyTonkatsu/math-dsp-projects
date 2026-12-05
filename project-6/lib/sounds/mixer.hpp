#pragma once

#include <string_view>
#include "complex.hpp"
#include "tokenizer.hpp"
#include "tokens.hpp"

struct Track {
  std::string track_path{};
  double R{0.99985};
};

struct Mix {
  std::string title{};
  int bpm{0};
  std::vector<Track> tracks{};
};

using MixerTokenizer =
  Tokenizer<WhitespaceToken, NewLineToken, DecimalToken, IntToken, TextToken>;

using MixerTokenVariant = typename MixerTokenizer::TokenVariant;

using MixerTokenList = std::vector<MixerTokenVariant>;

auto match_newline();

auto match_meta();
auto match_track();
auto match_mix();

std::optional<Mix> read_mix(std::string_view file_path);
std::vector<Complex> play_mix(const Mix& mix, const std::size_t sample_rate);
