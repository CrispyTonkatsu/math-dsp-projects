#pragma once

#include "complex.hpp"
#include <optional>
#include <vector>

struct NoteData {
  std::size_t sample_rate;
  double duration;
  double target_freq;
  double pluck_strength;
};

std::optional<NoteData> read_note(std::string_view string);

std::vector<Complex> play_note(
  const std::size_t sample_rate,
  const double duration,
  const double target_freq,
  const double pluck_strength
);
