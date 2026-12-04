#include <iostream>
#include <ostream>

#include "sheet-reader.hpp"
#include "sounds.hpp"
#include "utils.hpp"

int main(int argc, char** argv) {
  if (argc < 2) {
    std::cerr << "Missing song file" << std::endl;
    return 0;
  }

  constexpr std::size_t sample_rate{44100};

  const std::optional<std::vector<NoteData>> notes_opt{read_song(argv[1])};
  if (!notes_opt.has_value()) {
    return 0;
  }

  std::cout << argv[1] << std::endl;

  std::vector<Complex> samples{play_track(sample_rate, notes_opt.value())};

  WavData::write_wav("song.wav", WavData::create_new(std::move(samples)));

  return 0;
}
