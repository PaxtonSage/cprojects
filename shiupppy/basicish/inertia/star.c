#include <raylib.h>
#include <raymath.h>
#include <stdio.h>

#include <krime.h>
#include "globals.h"

void update();

struct ball {
    Vector2 pos;
    Vector2 vel;
    Vector2 acl;
    float mass;
    float size;
} ball;

void main() {
    InitWindow(1200, 800, windowTitle);
    SetTargetFPS(0);

    currentMonitor = GetCurrentMonitor();
    monitorWidth = GetMonitorWidth(currentMonitor);
    monitorHeight = GetMonitorHeight(currentMonitor);
    screenWidth = monitorWidth;
    screenHeight = monitorHeight;
    defaultFPS = GetMonitorRefreshRate(currentMonitor);

    SetTargetFPS(defaultFPS);
    SetWindowSize(screenWidth, screenHeight);
    ToggleBorderlessWindowed();

    ball.pos = (Vector2){110, 110};
    ball.vel = (Vector2){0, 0}; //meters/s
    ball.acl = (Vector2){0, 0}; //meters/s
    ball.mass = 10; //kg
    ball.size = 20;

    while(!WindowShouldClose()) {
        update();
        ClearBackground(kackground);
        BeginDrawing();
            DrawCircleV(ball.pos, ball.size, dked);
            DrawCircleV(ball.pos, ball.size-5, ked);

            DrawText(TextFormat("pos: x(%f), y(%f)\nvel: x(%f), y(%f)\nacl: x(%f), y(%f)", ball.pos.x, ball.pos.y, ball.vel.x/GetFrameTime(), ball.vel.y/GetFrameTime(), ball.acl.x/GetFrameTime(), ball.acl.y/GetFrameTime()), 10, 10, 20, WHITE);
        EndDrawing();
    }
    CloseWindow();
}

void update() {
    ball.acl.x = 1000 * GetFrameTime();
    ball.vel = Vector2Add(ball.vel, Vector2Scale(ball.acl, GetFrameTime()));
    ball.pos = Vector2Add(ball.pos, ball.vel);
}
