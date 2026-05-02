#include <raylib.h>
#include <raymath.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <strings.h>

#include "globals.h"
#include <krime.h>

int main() {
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
    //ToggleBorderlessWindowed();

    player = (Ship){
        .pos = (Vector2){0, screenHeight/2},
        .vel = (Vector2){0, 0},
        .acl = (Vector2){0, 0},
        .degAngle = 0,
        .radAngle = 0,
        .size = 20,
        .player = true,
        .color1 = ked,
        .color2 = dked,
        .thrust = 10000,
        .mass = 10
    };

    Triangle shape = {
        .p1 = (Vector2){0, -20},
        .p2 = (Vector2){-20 , 20},
        .p3 = (Vector2){20, 20}
    };

    while(!WindowShouldClose()) {
        input();
        ClearBackground(kackground);
        BeginDrawing();
            //DrawCircle(player.pos.x, player.pos.y, player.size, player.color1);
            DrawPoly(player.pos, 3, player.size, player.degAngle, player.color1);
            DrawText(TextFormat("MW:%d, MH:%d, SW:%d, SH:%d, CM:%d", monitorWidth, monitorHeight, screenWidth, screenHeight, currentMonitor), 20, 20, 20, WHITE);
            DrawText(TextFormat("pos: x(%f), y(%f)\nvel: x(%f), y(%f)\nacl: x(%f), y(%f)", player.pos.x, player.pos.y, player.vel.x, player.vel.y, player.acl.x, player.acl.y), 20, 60, 20, WHITE);
            DrawFPS(10, 10);
        EndDrawing();
    }
    CloseWindow();
}
float f = 1;
float fric;
void input() {
    if(IsKeyDown(KEY_W)) {
        player.acl = (Vector2){cos(player.radAngle) * player.thrust/(1+player.mass) * GetFrameTime(), sin(player.radAngle) * player.thrust * (1/(1+player.mass))* GetFrameTime()};
    } else {
        player.acl = (Vector2){0, 0};
    }
    if(IsKeyDown(KEY_A)) {
        player.degAngle-= 520 * GetFrameTime();
    }
    if(IsKeyDown(KEY_D)) {
        player.degAngle+= 520 * GetFrameTime();
    }

    player.radAngle = player.degAngle * PI/180;

    fric = 1 / (1 + (f * GetFrameTime())); //voodoo

    player.vel = Vector2Add(player.vel, Vector2Scale(player.acl, GetFrameTime()));
    player.vel = Vector2Scale(player.vel, fric);
    player.pos = Vector2Add(player.pos, player.vel);
}
