#include <raylib.h>
#include "consts.h"
#include <stdbool.h>
#include <raymath.h>

int main() {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, WINDOW_TITLE);
    SetTargetFPS(0);

    player.speed = 150;
    player.pos = (Vector2){700, 700};
    player.size = (Vector2){30, 30};
    player.vel = (Vector2){0, 0};

    while(!WindowShouldClose()) {
        getInput();
        update();
        ClearBackground(BLACK);
        BeginDrawing();
            draw();
        EndDrawing();
    }
    CloseWindow();
    return 0;
}

void update() {
    player.vel = Vector2Normalize(player.vel);
    player.vel = Vector2Scale(player.vel, player.speed * GetFrameTime());
    player.pos = Vector2Add(player.pos, player.vel);

    for(int x=0; x<MAP_SIZE; x++) {
        for(int y=0; y<MAP_SIZE; y++) {
            if(map[x][y] == 1) {
                if(CheckCollisionRecs((Rectangle){player.pos.x, player.pos.y, player.size.x, player.size.y}, (Rectangle){x*TILE_SIZE+X_OFFSET, y*TILE_SIZE+Y_OFFSET, TILE_SIZE, TILE_SIZE})) {
                    player.pos.x += player.pos.x + TILE_SIZE - ((x*TILE_SIZE)+X_OFFSET);
                    //player.pos.y += player.pos.y + player.size.y - ((y*TILE_SIZE)+Y_OFFSET);
                }
            }
       }
    }

}
void draw() {
    for(int x=0; x<MAP_SIZE; x++) {
        for(int y=0; y<MAP_SIZE; y++) {
            if(map[x][y] == 1) {
                DrawRectangle(x*TILE_SIZE+X_OFFSET, y*TILE_SIZE+Y_OFFSET, TILE_SIZE, TILE_SIZE, DARKBLUE);
            } else {
                DrawRectangle(x*TILE_SIZE+X_OFFSET, y*TILE_SIZE+Y_OFFSET, TILE_SIZE, TILE_SIZE, BLUE);
            }
       }
    }
    DrawRectangleV(player.pos, player.size, WHITE);
}

void getInput() {
    player.vel.x = IsKeyDown(KEY_D) - IsKeyDown(KEY_A);
    player.vel.y = IsKeyDown(KEY_S) - IsKeyDown(KEY_W);
}
