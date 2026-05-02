#include <raylib.h>
#include <raymath.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <strings.h>

#include "globals.h"
#include <krime.h>

void update();
void input();

int main() {
    InitWindow(1200, 800, windowTitle);
    SetTargetFPS(0);

    currentMonitor = GetCurrentMonitor();
    monitorWidth = GetMonitorWidth(currentMonitor);
    monitorHeight = GetMonitorHeight(currentMonitor);
    screenWidth = monitorWidth;
    screenHeight = monitorHeight;
    defaultFPS = GetMonitorRefreshRate(currentMonitor);

    mouse.range = 30;
    mouse.pos = GetMousePosition();

    ens[0].pos = (Vector2){0, 0};
    ens[0].size = 20;
    ens[0].isPlayer = true;
    ens[0].active = true;

    PlayerCamera.camera.target = ens[0].pos;
    PlayerCamera.camera.offset = (Vector2){screenWidth/2, screenHeight/2};
    PlayerCamera.camera.rotation = 0;
    PlayerCamera.camera.zoom = 1;

    PlayerCamera.focus = &ens[0].pos;
    PlayerCamera.owner = &ens[0];
    PlayerCamera.tension = 30;
    PlayerCamera.distance = Vector2Distance(PlayerCamera.camera.target, *PlayerCamera.focus);

    SetTargetFPS(defaultFPS);
    SetWindowSize(screenWidth-200, screenHeight-200);
    //ToggleBorderlessWindowed();

    while(!WindowShouldClose()) {
        input();
        update();

        ClearBackground(kackground);
        BeginMode2D(PlayerCamera.camera);
        for(int i=0; i<100; i++) {
            if(ens[i].active) {
                DrawCircleV(ens[i].pos, ens[i].size, ked);
            }
        }
        EndMode2D();

        BeginDrawing();
            DrawCircleV(mouse.pos, mouse.range, (Color){120, 150, 200, 150});
            DrawText("Click a circle to change camera target", 200, 200, 30, WHITE);
        EndDrawing();
    }
    CloseWindow();
    return 0;
}

void update() {

    PlayerCamera.distance = Vector2Distance(PlayerCamera.camera.target, *PlayerCamera.focus);

    PlayerCamera.camera.target.x += cos(Vector2LineAngle(PlayerCamera.camera.target, *PlayerCamera.focus)) * PlayerCamera.distance/PlayerCamera.tension;
    PlayerCamera.camera.target.y -= sin(Vector2LineAngle(PlayerCamera.camera.target, *PlayerCamera.focus)) * PlayerCamera.distance/PlayerCamera.tension;
}
void input() {
    for(int i=0; i<100; i++) {
        if(ens[i].active) {
            ens[i].vel = (Vector2){0, 0};
        }
    }
    PlayerCamera.owner->vel.x = (IsKeyDown(KEY_D) - IsKeyDown(KEY_A));
    PlayerCamera.owner->vel.y = (IsKeyDown(KEY_S) - IsKeyDown(KEY_W));

    for(int i=0; i<100; i++) {
        if(ens[i].active) {
            ens[i].pos = Vector2Add(ens[i].pos, Vector2Scale(Vector2Normalize(ens[i].vel), 5));
        }
    }

    mouse.pos = GetMousePosition();
    if(IsMouseButtonPressed(1)) {
        for(int i=0; i<100; i++) {
            if(!ens[i].active) {
                ens[i].active = true;
                ens[i].pos = GetScreenToWorld2D(mouse.pos, PlayerCamera.camera);
                ens[i].size = 30;
                ens[i].isPlayer = false;
                break;
            }
        }
    }

    if(IsMouseButtonPressed(0)) {
        for(int i=0; i<100; i++) {
            if(ens[i].active && !ens[i].isPlayer) {
                if(Vector2Distance(ens[i].pos, GetScreenToWorld2D(mouse.pos, PlayerCamera.camera)) < ens[i].size + mouse.range) {
                    PlayerCamera.focus = &ens[i].pos;
                    PlayerCamera.owner->isPlayer = false;
                    PlayerCamera.owner = &ens[i];
                    ens[i].isPlayer = true;
                    break;
                }
            }
        }
    }
}
