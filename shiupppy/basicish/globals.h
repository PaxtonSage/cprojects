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

typedef struct Ship {
    Vector2 pos;
    Vector2 vel;
    Vector2 acl;
    float degAngle;
    float radAngle;
    float size;
    float thrust;
    bool player;
    Color color1;
    Color color2;
    float mass;
} Ship;

typedef struct Triangle{
    Vector2 p1;
    Vector2 p2;
    Vector2 p3;
} Triangle;

Ship player;

void input();

#endif
