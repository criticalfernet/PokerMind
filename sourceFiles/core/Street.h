#pragma once

#include <cstdint>
#include <ostream>

enum class Street : std::uint8_t {
  PreFlop, Flop, Turn, River, Showdown
};

inline std::ostream& operator<<(std::ostream& os, Street street) {
  switch (street) {
    case Street::PreFlop: return os << "Pre-Flop";
    case Street::Flop: return os << "Flop";
    case Street::Turn: return os << "Turn";
    case Street::River: return os << "River";
    case Street::Showdown: return os << "Showdown";
    default: return os << "Unknown";
  }
}