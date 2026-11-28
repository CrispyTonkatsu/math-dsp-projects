#pragma once

#include "complex.hpp"
#include <vector>

// TODO: Left off here figuring out how we want the piece to be made

std::vector<Complex> play_note(
  const std::size_t sample_rate,
  const double duration,
  const double target_freq,
  const double pluck_strength
);
