#include <array>
#include <cmath>
#include <iostream>

#include "sounds.hpp"
#include "utils.hpp"

int main(int argc, char** argv) {
  if (argc < 2) {
    std::cerr << "Missing starting frequency" << std::endl;
    return 0;
  }

  const double start_freq{std::stod(argv[1])};

  constexpr std::size_t sample_rate{44100};
  constexpr std::size_t duration{1};

  const std::array<std::size_t, 8> scale{0, 2, 4, 5, 7, 9, 11, 12};

  std::vector<Complex> samples{};
  for (std::size_t i{0}; i < 8; i++) {
    const double target_freq{start_freq * std::pow(2.0, scale[i] / 12.0)};

    std::vector<Complex> string{
      play_note(sample_rate, duration, target_freq, 0.5)
    };

    samples.insert(samples.end(), string.begin(), string.end());
  }

  WavData::write_wav(
    std::to_string(static_cast<std::size_t>(start_freq * 100.0))
      + "strings.wav",
    WavData::create_new(std::move(samples))
  );

  return 0;
}
