#pragma once

#include <cstdint>
#include <fstream>
#include <iostream>
#include <optional>
#include <string_view>
#include <vector>

#include "complex.hpp"

template<typename T, std::optional<T>(F)(std::string_view)>
std::optional<std::vector<T>> read_file(
  std::string_view file_path,
  std::optional<std::size_t> read_until
) {
  std::ifstream file{file_path.data()};

  if (!file.is_open()) {
    std::cerr << "File not found: " << file_path << "\n";
    return std::nullopt;
  }

  std::vector<T> output;
  std::size_t lines_read{0};

  while (!file.eof()) {
    std::string buffer{};
    std::getline(file, buffer);

    const std::optional<T> number_opt{F(buffer)};
    if (!number_opt) {
      std::cerr << "[FileReader] Invalid data: " << buffer << "\n";
      return std::nullopt;
    }

    output.push_back(number_opt.value());
    lines_read++;

    if (read_until && lines_read == *read_until) {
      break;
    }
  }

  if (read_until && output.size() != *read_until) {
    std::cerr << "Not enough numbers: " << *read_until << "\n";
    return std::nullopt;
  }

  return output;
}

struct WavData {
  struct ChunkHeader {
    std::uint32_t type{0};
    std::uint32_t size{0};
  };

  static_assert(sizeof(ChunkHeader) == 8, "ChunkHeader must be 8 bytes");

  struct RiffChunk {
    ChunkHeader header;

    std::uint32_t file_format{0};
  };

  static_assert(sizeof(RiffChunk) == 12, "RiffChunk must be 12 bytes");

  struct FormatChunk {
    ChunkHeader header;

    std::uint16_t audio_format{0};
    std::uint16_t channel_count{0};

    std::uint32_t sample_rate{0};
    std::uint32_t bytes_per_second{0};

    std::uint16_t bytes_per_block{0}; // Bytes per "frame"
    std::uint16_t bits_per_sample{0};
  };

  static_assert(sizeof(FormatChunk) == 24, "FormatChunk must be 24 bytes");

  struct DataChunk {
    ChunkHeader header;
  };

  static WavData create_new(std::vector<Complex>&& values);
  static std::optional<WavData> read_wav(std::string_view file_path);
  static void write_wav(std::string_view file_name, const WavData& wav_data);

  RiffChunk riff{};
  FormatChunk fmt{};
  DataChunk data_info{};

  std::vector<Complex> samples{};
};
