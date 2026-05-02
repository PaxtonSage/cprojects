#ifndef CONSTS_H_
#define CONSTS_H_

#include <stdbool.h>

#define SCREEN_WIDTH 1200
#define SCREEN_HEIGHT 1200
#define WINDOW_TITLE "gamer"

void update();
void getInput();
void draw();

#define TILE_SIZE 40
#define MAP_SIZE 10
#define X_OFFSET SCREEN_WIDTH/2 - TILE_SIZE*MAP_SIZE/2
#define Y_OFFSET SCREEN_HEIGHT/2 - TILE_SIZE*MAP_SIZE/2

int map[10][10] = {{1,1,1,1,1,1,1,1,1,1},
                  {1,0,0,0,0,0,0,0,0,1},
                  {1,0,0,0,0,0,0,0,0,1},
                  {1,0,0,0,0,0,0,0,0,1},
                  {1,0,0,0,0,0,0,0,0,1},
                  {1,0,0,0,0,0,0,0,0,1},
                  {1,0,0,0,0,0,0,0,0,1},
                  {1,0,0,0,0,0,0,0,0,1},
                  {1,0,0,0,0,0,0,0,0,1},
                  {1,1,1,1,1,1,1,1,1,1}};

struct Player {
    Vector2 pos;
    Vector2 vel;
    Vector2 size;
    int speed;
} player;

struct Block {
    bool active;
    Vector2 pos;
    Vector2 size;
} blocks[100];

#endif
