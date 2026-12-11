#pragma once

#include "raylib.h"
#include "raymath.h"
#include <cstdint>
#include "GLOBALS.h"

class SmallCircle
{
    public:

    float radius;
    Vector2 pos;
    Vector2 vel;
    Vector2 accel;

    SmallCircle(Vector2 p, Vector2 v, Vector2 a, float r)
    {
        pos = p;
        vel = v;
        accel = a;
        radius = r;
    }

    void update(float dt)
    {
        //Velocity verlet integration
        pos = pos + vel * dt + accel * dt * dt * 0.5f;
        vel = vel + accel * dt * 0.5f;

        calculateNewAccel();

        vel = vel + accel * dt * 0.5f;
    }

    void Draw()
    {
        DrawCircleV(pos, radius, WHITE);
    }

    void calculateNewAccel()
    {

    }

    void reflectVelocity(Vector2 norm)
    {
        norm = Vector2Normalize(norm);
        vel = Vector2Reflect(vel, norm);
    }

    void resolveCollisions(SmallCircle& otherCircle)
    {
        Vector2 collisionAxis = otherCircle.pos - pos;
        float dist = Vector2Length(collisionAxis);
        const float minDist = radius + otherCircle.radius;
        float m1 = 1.0f;
        float m2 = 1.0f;
        float invMass1 = 1.0f / m1;
        float invMass2 = 1.0f / m2;
        float invMassSum = invMass1 + invMass2;
        
        if (dist < minDist)
        {
            const Vector2 norm = Vector2Normalize(collisionAxis);
            const float delta = minDist - dist;

            // 1. Resolving positions, so that the circles do not overlap anymore.
            pos -= norm * delta * 0.5f;
            otherCircle.pos += norm * delta * 0.5f;

            // 2. Resolving velocities, I don't fully understand this, research this later

            Vector2 relativeVel = otherCircle.vel - vel;
            float vn = Vector2DotProduct(relativeVel, norm);

            if(vn < 0.0f)
            {
                float j = -(1.0f + GLOBALS::RESTITUTION) * vn / invMassSum;
                Vector2 impulse = norm * j;

                vel -= impulse * invMass1;
                otherCircle.vel += impulse * invMass2;

            }
        }
    }

};