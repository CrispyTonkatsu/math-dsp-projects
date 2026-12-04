#pragma once

#include "complex.hpp"
#include "sheet-reader.hpp"
#include <vector>

std::vector<Complex> play_note(
  const std::size_t sample_rate,
  const double duration,
  const double target_freq,
  const double pluck_strength
);

std::vector<Complex> play_track(
  const std::size_t sample_rate,
  const std::vector<NoteData>& notes,
  const double BPM
);
