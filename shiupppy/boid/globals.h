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
#define GUYS 250

//Components that you be needing (transform...)

typedef struct Ship {
    bool active;
    Vector2 pos;
    Vector2 vel;
    int size;
    Color color;
} Ship;

typedef struct Triangle{
    Vector2 p1;
    Vector2 p2;
    Vector2 p3;
} Triangle;

Ship asd[GUYS];

void input();
void draw();
void update();

#endif
