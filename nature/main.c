#include <raylib.h>
#include <raymath.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "globals.h"

int main() {
    InitWindow(0, 0, windowTitle);
    SetTargetFPS(144);

    currentMonitor = GetCurrentMonitor();
    monitorWidth = GetMonitorWidth(currentMonitor);
    monitorHeight = GetMonitorHeight(currentMonitor);
    screenWidth = monitorWidth;
    screenHeight = monitorHeight;
    defaultFPS = GetMonitorRefreshRate(currentMonitor);

    SetTargetFPS(defaultFPS);
    SetWindowSize(screenWidth, screenHeight);
    ToggleBorderlessWindowed();

    srand(time(0));

    player.pos = (Vector2){mapWidth*tileSize/2, mapHeight*tileSize/2};

    camera.target = player.pos;
    camera.offset = (Vector2){screenWidth/2, screenHeight/2};
    camera.zoom = 1.0f;
    camera.rotation = 0;

    for(int x=0; x<mapWidth; x++)
    for(int y=0; y<mapHeight; y++)
    for(int z=0; z<mapZ; z++) {
        map[x][y][z].tType = empty;
    }
    for(int x=0; x<mapWidth; x++)
    for(int y=0; y<mapHeight; y++) {
        map[x][y][0].tType = rand() % 4 ? grass : water;
    }
    for(int x=0; x<mapWidth; x++)
    for(int y=0; y<mapHeight; y++) {
        if(rand()%12 == 0) map[x][y][1].tType = wood;
    }
    for(int x=0; x<mapWidth; x++)
    for(int y=0; y<mapHeight; y++) {
        if(rand()%12 == 0) {map[x][y][1].tType = stone;}
    }


    while(!WindowShouldClose()) {
        input();
        update();
        BeginDrawing();
        ClearBackground(WHITE);
            BeginMode2D(camera);
                draw();
            EndMode2D();
            DrawCircleV(GetMousePosition(), 5, WHITE);
        EndDrawing();
    }
    CloseWindow();
    return 0;
}

void update() {
    player.pos = Vector2Add(player.pos, Vector2Scale(player.vel, GetFrameTime()));

    camera.target = Vector2Subtract(player.pos, Vector2Scale(player.size, -.5));

    for(int x=0; x<mapWidth; x++)
    for(int y=0; y<mapHeight; y++)
    for(int z=0; z<mapZ; z++) {
        if(CheckCollisionPointRec(GetScreenToWorld2D(GetMousePosition(), camera), (Rectangle){x*tileSize, y*tileSize, tileSize, tileSize})) {
        }
        if(map[x][y][z].tType.uuid == 4) {
            if(map[x][y][z-1].tType.uuid == water.uuid) {
                map[x][y][z].tType = empty;
            }
        }
    }
}

void input() {
    player.vel.x = (IsKeyDown(KEY_D) - IsKeyDown(KEY_A)) * player.speed;
    player.vel.y = (IsKeyDown(KEY_S) - IsKeyDown(KEY_W)) * player.speed;
}

void draw() {
    for(int x=0; x<mapWidth; x++)
    for(int y=0; y<mapHeight; y++) {
        DrawRectangle(x*tileSize-1, y*tileSize-1, tileSize+2, tileSize+2, BLACK);
        for(int z=0; z<mapZ; z++) {
            DrawRectangle(x*tileSize + (tileSize-map[x][y][z].tType.size.x)/2, y*tileSize + (tileSize-map[x][y][z].tType.size.y), map[x][y][z].tType.size.x, map[x][y][z].tType.size.y, map[x][y][z].tType.color);
        }
    }
    for(int i=0; i<entityCount; i++){
        DrawRectangleV(entities[i]->pos, entities[i]->size, BLACK);
    }
}
