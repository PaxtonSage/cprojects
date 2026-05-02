#include <raylib.h>
#include <raymath.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <strings.h>

#include "globals.h"
#include <krime.h>

int maxSpeed = 100;
int flockRange = 500;
int separationRange = 50;

float separationForce = 10;
float cohesionForce = 0.001;
float alignmentForce = 0.001;

Vector2 avgPos, avgVel, avgDist;
float distance;
int neighbors;

int main() {
    InitWindow(1200, 800, windowTitle);
    SetTargetFPS(0);

    currentMonitor = GetCurrentMonitor();
    monitorWidth = GetMonitorWidth(currentMonitor);
    monitorHeight = GetMonitorHeight(currentMonitor);
    screenWidth = monitorWidth - 100;
    screenHeight = monitorHeight - 100;
    defaultFPS = GetMonitorRefreshRate(currentMonitor);

    SetTargetFPS(defaultFPS);
    SetWindowSize(screenWidth, screenHeight);
    //ToggleBorderlessWindowed();

    for(int i=0; i<GUYS; i++) {
        asd[i] = (Ship){
            .active = true,
            .pos = (Vector2){GetRandomValue(0, screenWidth), GetRandomValue(0, screenHeight)},
            .vel = (Vector2){GetRandomValue(-maxSpeed, maxSpeed), GetRandomValue(-maxSpeed, maxSpeed)},
            .size = 15,
            .color = klue,
        };
    }

    while(!WindowShouldClose()) {
        input();
        update();
        ClearBackground(kackground);
        BeginDrawing();
            draw();
        EndDrawing();
    }
    CloseWindow();
}

void update() {
    for(int i=0; i<GUYS; i++) {
        avgDist = (Vector2){0, 0};
        avgPos = (Vector2){500, 500};
        avgVel = (Vector2){0, 0};
        neighbors = 0;
        distance = 0;
        for(int other=0; other<GUYS; other++) {
            distance = Vector2Distance(asd[i].pos, asd[other].pos);
            if(other!=i && distance < flockRange) {
                //Separation
                    if(distance < separationRange) {
                        avgDist = Vector2Add(avgDist, Vector2Subtract(asd[i].pos, asd[other].pos));
                    }

                //Cohesion
                    avgPos = Vector2Add(avgPos, asd[other].pos);

                //Alignment
                    avgVel = Vector2Add(avgVel, asd[other].vel);

                neighbors++;
            }
        }
        if(neighbors > 0) {
            avgDist = Vector2Scale(avgDist, 1/neighbors);
            avgPos = Vector2Scale(avgPos, 1/neighbors);
            avgVel = Vector2Scale(avgVel, 1/neighbors);
        }
        // asd[i].vel = Vector2Add(asd[i].vel, Vector2Scale(avgDist, GetFrameTime() * separationForce));
        // asd[i].vel = Vector2Add(asd[i].vel, Vector2Scale(avgPos, GetFrameTime() * cohesionForce));
        // asd[i].vel = Vector2Add(asd[i].vel, Vector2Scale(avgVel, GetFrameTime() * alignmentForce));

        asd[i].vel = Vector2Add(asd[i].vel, avgDist);
        asd[i].vel = Vector2Add(asd[i].vel, Vector2Scale(Vector2Subtract(avgPos, asd[i].pos), cohesionForce * GetFrameTime()));
        asd[i].vel = Vector2Add(asd[i].vel, avgVel);

        asd[i].vel = Vector2Normalize(asd[i].vel);

        asd[i].pos = Vector2Add(asd[i].pos, Vector2Scale(asd[i].vel, GetFrameTime() * 400));
    }
}

void draw() {
    for(int i=0; i<GUYS; i++) {
        if(asd[i].active) {
            DrawPoly(asd[i].pos, 3, asd[i].size, 0, asd[i].color);
            DrawLineV(asd[i].pos, Vector2Add(asd[i].pos, Vector2Scale(asd[i].vel, 30)), WHITE);
        }
    }
}

void input() {

}
