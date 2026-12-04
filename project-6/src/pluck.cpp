#include <iostream>
#include <ostream>

#include "sounds.hpp"
#include "utils.hpp"

int main(int argc, char** argv) {
  if (argc < 2) {
    std::cerr << "Missing starting frequency" << std::endl;
    return 0;
  }

  const double start_freq{std::stod(argv[1])};

  constexpr std::size_t sample_rate{44100};
  constexpr double duration{1.0};

  std::vector<Complex> samples{};
  for (std::size_t i{0}; i < 8; i++) {
    std::vector<Complex> string{
      play_note(sample_rate, duration, start_freq, 0.2)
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
