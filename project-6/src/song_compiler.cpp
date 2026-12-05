#include <iostream>
#include <ostream>

#include "mixer.hpp"
#include "utils.hpp"

int main(int argc, char** argv) {
  if (argc < 2) {
    std::cerr << "Missing mix file" << std::endl;
    return 0;
  }

  constexpr std::size_t sample_rate{44100};

  const std::optional<Mix> mix_opt{read_mix(argv[1])};

  if (!mix_opt.has_value()) {
    return 0;
  }

  std::vector<Complex> samples{play_mix(mix_opt.value(), sample_rate)};

  WavData::write_wav(
    mix_opt->title + ".wav",
    WavData::create_new(std::move(samples))
  );

  return 0;
}
