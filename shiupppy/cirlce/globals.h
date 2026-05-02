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
#define ballNum 500


typedef struct Ball {
    Vector2 pos;
    Vector2 vel;
    int size;
    int mass;
} Ball;

Ball balls[ballNum];



void input();
void draw();
void update();

#endif
