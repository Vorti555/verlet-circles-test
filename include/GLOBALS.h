#pragma once

#include "raylib.h"
#include <cstdint>

namespace GLOBALS
{
    const Vector2 g = {0.0f, 981.0f};
    const uint16_t NUM_CIRCLES = 20;
    const float SRADIUS = 20.0f;
    const uint8_t SUB_STEPS = 8;
    const uint16_t SCREEN_WIDTH = 1600;
    const uint16_t SCREEN_HEIGHT = 900;
    const float DT_MULTIPLIER = 1.0f;
    const float RESTITUTION = 0.98f;

}