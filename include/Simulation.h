#pragma once

#include "BigCircle.h"
#include "SmallCircle.h"
#include "raylib.h"
#include "raymath.h"
#include <cstdint>
#include <vector>
#include "GLOBALS.h"

class Simulation
{

    private:

    float spawnTimer;

    public:

    BigCircle bCircle = BigCircle(Vector2{0,0}, 250);

    std::vector<SmallCircle> container;

    void resolveCollisions()
    {
        const uint32_t objCount = container.size();

        for (int i = 0; i < objCount; ++i)
        {
            SmallCircle& circle = container[i];

            for(int k = i + 1; k < objCount; ++k)
            {
                SmallCircle& otherCircle = container[k];
                circle.resolveCollisions(container[k]);
            }
        }
    }

    void updateObjects(float dt)
    {
        for (SmallCircle& circle : container)
            circle.update(dt);
        
    }

    void Update(float dt)
    {
        const float sub_dt = dt / static_cast<float>(GLOBALS::SUB_STEPS);

        for (uint8_t step = 0; step < GLOBALS::SUB_STEPS; ++step)
        {
            updateObjects(sub_dt);
            resolveCollisions();
            applyConstraints();

        }

    }

    void addObject()
    {
        float r = static_cast <float> (rand()) / static_cast <float> (RAND_MAX/20);
        container.emplace_back(Vector2{0, 0}, Vector2{r, 0}, GLOBALS::g, GLOBALS::SRADIUS);
    }

    void init()
    {
        for(int i{GLOBALS::NUM_CIRCLES}; i > 0; --i)
        {
            addObject();
        }
    }

    void applyConstraints()
    {
        for (SmallCircle& circle : container)
        {
            if(!bCircle.CheckCollisions(circle.pos, circle.radius)) 
            {
                circle.pos = Vector2ClampValue(circle.pos, 0, bCircle.radius - circle.radius);

                const Vector2 norm = Vector2Normalize(circle.pos - bCircle.pos);

                if(Vector2DotProduct(circle.vel, norm) > 0.0f)
                    circle.vel = Vector2Reflect(circle.vel, norm) * GLOBALS::RESTITUTION;

            }
        }
    }

    void spawn(float dt)
    {
        float spawnInterval = 0.1f;
        spawnTimer += dt;
        if(container.size() < GLOBALS::NUM_CIRCLES)
            if(spawnTimer >= spawnInterval)
            {
                spawnTimer -= spawnInterval;
                addObject();
            }
    }
};