#pragma once

#include "raylib.h"
#include "raymath.h"

class BigCircle
{
    public:

    Vector2 pos;
    float radius;

    void Draw()
    {
        DrawCircleV(pos, radius, BLACK);
    }

    BigCircle(Vector2 p, float r)
    {
        pos = p;
        radius = r;
    }

    bool CheckCollisions(Vector2 otherCirclePos, float otherRadius)
    {
        return (Vector2Distance(pos, otherCirclePos) + otherRadius <= radius);
    }

};