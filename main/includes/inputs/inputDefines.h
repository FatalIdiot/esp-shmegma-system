#pragma once

#include <cstdint>

enum class ButtonName : uint8_t {
    UP,
    DOWN
};

enum class ButtonState : uint8_t {
    PRESSED = 0,
    RELEASED = 1
};