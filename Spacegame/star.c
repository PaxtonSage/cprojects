#include <raylib.h>
#include <raymath.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <strings.h>

#include "globals.h"
#include "systems.h"
#include <krime.h>

int main() {
    currentMonitor = GetCurrentMonitor();
    screenWidth = GetMonitorWidth(currentMonitor);
    screenHeight = GetMonitorHeight(currentMonitor);
    defaultFPS = GetMonitorRefreshRate(currentMonitor);
    //windowTitle = malloc(strlen(GetMonitorName(currentMonitor)));
    //*windowTitle = malloc(strlen("suhhhh dude"));
    strcpy(windowTitle, "cock");

    SetConfigFlags(FLAG_WINDOW_UNDECORATED);

    InitWindow(screenWidth/2, screenHeight/2, windowTitle);
    SetTargetFPS(defaultFPS);

    while(!WindowShouldClose()) {
        ClearBackground(kackground);
        BeginDrawing();
            DrawCircle(200, 200, 10, ked);
        EndDrawing();
    }

    CloseWindow();
    //free(windowTitle);
}
