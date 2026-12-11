#pragma once

#include "GLOBALS.h"
#include "Simulation.h"
#include "raylib.h"

class Renderer 
{
    private:

    Camera2D cam = 
    {
        Vector2{GLOBALS::SCREEN_WIDTH/2.0f, GLOBALS::SCREEN_HEIGHT/2.0f},
        {0.0f, 0.0f}, 
        0.0f, 
        1.0f
    };

    public: 

    void render(Simulation& sim)
    {
        if(IsWindowResized()) cam.offset = (Vector2){ GetRenderWidth()/2.0f, GetRenderHeight()/2.0f };

        BeginDrawing();

            ClearBackground(GRAY);

            BeginMode2D(cam);

                sim.bCircle.Draw();
                for(int i = 0; i < sim.container.size(); ++i) 
                    sim.container[i].Draw();

            EndMode2D();

            DrawFPS(10, 1.0);

        EndDrawing();
    }
};