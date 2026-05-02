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

//Components that you be needing (transform...)
int count = 15;

typedef struct {
    Vector2 pos;
    Vector2 vel;
    Vector2 acl;
    int size;
    int speed;
    Color color;
    bool active;
    float angle;
} Thing;
Thing dot[100];
Thing player;

struct {
    Vector2 pos;
    int size;
    Color color;
    bool held;
} mouse;

void input();
void update();
void draw();

#endif
