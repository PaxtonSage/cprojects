#ifndef GLOBALS_H
#define GLOBALS_H

//Window shit
int screenWidth;
int screenHeight;
int currentMonitor;
int monitorWidth;
int monitorHeight;
int defaultFPS;
char windowTitle[10] = "balls";

typedef struct {
    bool active;
    Vector2 pos;
    Vector2 vel;
    float size;
    bool isPlayer;
} PT;

typedef struct {
    Camera2D camera;
    Vector2 *focus;
    int tension;
    float distance;
    PT *owner;
} PC;
PC PlayerCamera;

struct mouse {
    Vector2 pos;
    int range;
} mouse;

PT ens[100];

#endif
