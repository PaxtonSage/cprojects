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
    SetWindowSize(screenWidth-600, screenHeight-600);
    //ToggleBorderlessWindowed();

    player.pos = (Vector2){400, 400};
    player.vel = (Vector2){0, 0};
    player.acl = (Vector2){1000, 0};
    player.size = 25;
    player.speed = 1000;
    player.color = ked;

    mouse.size = 500;

    while(!WindowShouldClose()) {
        input();
        update();
        ClearBackground(kackground);
        BeginDrawing();
            draw();
        EndDrawing();
    }
    CloseWindow();
    return 0;
}
// could make the inventory like the stack on a pc, but upgrade to be like heap??? could change time it takes to do an action!!!
void update() {
    player.vel = Vector2Add(player.vel, Vector2Scale(player.acl, GetFrameTime()));
    player.pos = Vector2Add(player.pos, Vector2Scale(player.vel, GetFrameTime()));
    player.vel = Vector2Scale(player.vel, 1/(1+GetFrameTime()) * .999);

    for(int i=0; i<100; i++) {
        if(dot[i].active) {
            dot[i].vel = Vector2Add(dot[i].vel, Vector2Scale(dot[i].acl, GetFrameTime()));

            dot[i].vel = Vector2Scale(dot[i].vel, 1/(1+GetFrameTime()) * .999);

            dot[i].pos = Vector2Add(dot[i].pos, Vector2Scale(dot[i].vel, GetFrameTime()));

            dot[i].acl = (Vector2){0, 0};

            for(int k=0; k<100; k++) {
                if(dot[k].active && k != i) {
                    if(Vector2Distance(dot[i].pos, dot[k].pos) < dot[i].size + dot[k].size) {
                        dot[i].pos.x -= cos(Vector2LineAngle(dot[i].pos, dot[k].pos));
                        dot[i].pos.y += sin(Vector2LineAngle(dot[i].pos, dot[k].pos));
                    }
                }
            }
        }
    }

    player.acl = (Vector2){0 ,0};
}

void input() {
    player.acl.x += (IsKeyDown(KEY_D) - IsKeyDown(KEY_A)) * player.speed;
    player.acl.y += (IsKeyDown(KEY_S) - IsKeyDown(KEY_W)) * player.speed;
    player.angle = Vector2LineAngle(player.pos, GetMousePosition());

    if(IsMouseButtonPressed(0) && count > 0) {
        for(int i=0; i<100; i++) {
            if(!dot[i].active) {
                dot[i].active = true;
                dot[i].pos = player.pos;
                dot[i].size = 10;
                dot[i].color = klue;
                dot[i].speed = 500;
                dot[i].vel.x = cos(player.angle) * dot[i].speed + player.vel.x;
                dot[i].vel.y = -sin(player.angle) * dot[i].speed + player.vel.y;
                count--;
                break;
            }
        }
    }

    if(IsMouseButtonDown(1)) {
        mouse.held = true;
        for(int i=0; i<100; i++) {
            if(dot[i].active && Vector2Distance(dot[i].pos, player.pos) < mouse.size) {
                dot[i].vel.x += cos(Vector2LineAngle(dot[i].pos, player.pos)) * Vector2Distance(dot[i].pos, player.pos)/20;
                dot[i].vel.y += -sin(Vector2LineAngle(dot[i].pos, player.pos)) * Vector2Distance(dot[i].pos, player.pos)/20;
                if(Vector2Distance(dot[i].pos, player.pos) < dot[i].size + player.size) {
                    dot[i].active = false;
                    count++;
                }
            }
        }
    } else {
        mouse.held = false;
    }
}

void draw() {
    for(int i=0; i<100; i++) {
        if(dot[i].active) {
            DrawCircleV(dot[i].pos, dot[i].size, dot[i].color);
        }
    }
    if(mouse.held) {
        DrawCircleV(player.pos, mouse.size, (Color){255, 255, 255, 50});
    }
    DrawCircleV(player.pos, player.size, player.color);
}
