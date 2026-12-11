#include "GLOBALS.h"
#include "raylib.h"
#include "Simulation.h"
#include "Renderer.h"



int main()
{
    float dt = 0.016f;
    float time = GetTime();

    Simulation sim;
    Renderer renderer;



    InitWindow(GLOBALS::SCREEN_WIDTH, GLOBALS::SCREEN_HEIGHT, "circles");
    SetWindowState(FLAG_WINDOW_RESIZABLE);

    SetTargetFPS(120);



    while (!WindowShouldClose())
    {
        dt = GetFrameTime();    if(dt > 0.05f) dt = 0.05f;


        sim.spawn(dt);
        sim.Update(dt * GLOBALS::DT_MULTIPLIER);
        renderer.render(sim);

    
    }

    CloseWindow();


    return 0;
}
