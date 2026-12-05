#include "sounds.hpp"
#include "filters.hpp"
#include <cstdint>
#include <numbers>

std::vector<Complex> play_note(
  const std::size_t sample_rate,
  const double duration,
  const double target_freq,
  const double pluck_strength
) {
  constexpr uint16_t max_sample{15000};
  constexpr uint16_t max_bound{2 * max_sample + 1};
  const std::size_t length{static_cast<std::size_t>(sample_rate * duration)};

  std::vector<Complex> samples;
  samples.resize(length);

  const double target_value{(sample_rate / target_freq) - 0.5};
  const std::size_t L{static_cast<std::size_t>(target_value)};

  const std::size_t noise_length{static_cast<std::size_t>(pluck_strength * L)};

  for (std::size_t i{0}; i < noise_length; i++) {
    const int sample{(std::rand() % max_bound) - max_sample};

    samples[i] =
      Complex::from_cartesian(static_cast<double>(sample) / max_sample, 0.0);
  }

  {
    using namespace filters;

    const double delta{target_value - static_cast<double>(L)};
    const double half_omega{
      std::numbers::pi_v<double> * (target_freq / sample_rate)
    };

    // Getting the coefficient from delta
    const double fine_tune{
      std::sin((1 - delta) * half_omega) / std::sin((1 + delta) * half_omega)
    };

    // TODO: Make R independent of duration
    // const double R{
    //   std::pow(0.001, (1.0 / (duration * static_cast<double>(sample_rate))))
    // };

    apply_filters<LowPass, AllPass, Comb>(
      std::tuple{
        LowPass::Config{.a = 0.5},
        AllPass::Config{.a = fine_tune},
        Comb::Config{.R = 0.99985, .L = L},
    },
      samples
    );
  }

  // TODO: Consider adding a fadeout at the end just so it's better sounding

  return samples;
}

std::vector<Complex> play_track(
  const std::size_t sample_rate,
  const std::vector<NoteData>& notes,
  const double BPM
) {
  std::vector<Complex> output;

  for (const NoteData& note: notes) {
    const double duration_seconds{note.duration * (60.0 / BPM)};

    const std::vector<Complex>& string{
      play_note(sample_rate, duration_seconds, note.frequency, note.intensity)
    };

    output.insert(output.end(), string.begin(), string.end());
  }

  return output;
}
