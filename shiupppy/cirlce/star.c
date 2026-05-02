#include <raylib.h>
#include <raymath.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <strings.h>
#include <math.h>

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
    SetWindowSize(screenWidth-200, screenHeight-200);
    //ToggleBorderlessWindowed();

    for(int i=0; i<ballNum; i++) {
        balls[i].pos = (Vector2){GetRandomValue(0, screenWidth), GetRandomValue(0, screenHeight)};
        balls[i].vel = (Vector2){GetRandomValue(-10, 10), GetRandomValue(-10, 10)};
        balls[i].size = GetRandomValue(15, 35);
        balls[i].mass = (balls[i].size^2)*PI;
    }

    balls[0].size = 60;
    balls[1].size = 80;
        while(!WindowShouldClose()) {
        input();
        for(int i=0; i<10; i++) {
            update();
        }
        ClearBackground(kackground);
        BeginDrawing();
            draw();
        EndDrawing();
    }
    CloseWindow();
}
float distance;
float overlap;
float angle;
void update() {
    balls[1].pos = (Vector2){500, 500};
    balls[0].pos = GetMousePosition();
    for(int i=0; i<ballNum; i++) {
        balls[i].pos = Vector2Add(balls[i].pos, Vector2Scale(balls[i].vel, GetFrameTime()));
        for(int k=0; k<ballNum; k++) {
            if(i != k && i!=1) {
                distance = Vector2Distance(balls[i].pos, balls[k].pos);
                if(distance < balls[i].size + balls[k].size) {
                    overlap = (balls[i].size + balls[k].size) - distance;
                    angle = Vector2LineAngle(balls[i].pos, balls[k].pos);
                    balls[i].pos.x -= cos(angle) * overlap/2;
                    balls[i].pos.y += sin(angle) * overlap/2;
                }
            }
        }
    }
}

void draw() {
    for(int i=0; i<ballNum; i++) {
        DrawCircleV((Vector2){balls[i].pos.x - cos(Vector2LineAngle(balls[i].pos, (Vector2){1000, 400})) * 25, balls[i].pos.y + sin(Vector2LineAngle(balls[i].pos, (Vector2){1000, 400})) * 25}, balls[i].size + 1, BLACK);
    }
    for(int i=0; i<ballNum; i++) {
        DrawCircleV(balls[i].pos, balls[i].size, klue);
    }
}

void input() {

}
