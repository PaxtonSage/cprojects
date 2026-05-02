#ifndef GLOBALS_H
#define GLOBALS_H_

int currentMonitor;
int monitorWidth;
int monitorHeight;
int screenWidth;
int screenHeight;
int defaultFPS;

char windowTitle[12] = "cock";

void input();
void update();
void draw();

#define mapWidth 20
#define mapHeight 20
#define mapZ 2

#define tileSize 80

typedef struct {
    Color color;
    Vector2 size;
    int uuid;
} TileType;

TileType empty = {(Color){255, 255, 255, 10}, (Vector2){tileSize, tileSize}, 0};
TileType grass = {(Color){50, 200, 50, 255}, (Vector2){tileSize, tileSize}, 1};
TileType stone = {(Color){100, 100, 100, 255}, (Vector2){tileSize, tileSize}, 2};
TileType water = {(Color){50, 50, 200, 255}, (Vector2){tileSize, tileSize}, 3};
TileType wood = {(Color){100, 50, 20, 255}, (Vector2){tileSize/2, tileSize-10}, 4};

typedef struct{
    TileType tType;
} Tile;

typedef struct {
    Vector2 pos;
    Vector2 vel;
    Vector2 size;
    int speed;
} Entity;

Entity player = {(Vector2){10, 10}, (Vector2){0, 0}, (Vector2){30, 30}, 100};

int entityCount = 1;
Entity *entities[1] = {&player};

Camera2D camera;

Tile map[mapWidth][mapHeight][mapZ];

#endif
