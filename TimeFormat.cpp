#include "TimeFormat.hpp"

std::string formatTime(int seconds) {
    if (seconds < 60) {
        return std::to_string(seconds) + "s";
    }
    return std::to_string(seconds / 60) + "m " + std::to_string(seconds % 60) + "s";
}