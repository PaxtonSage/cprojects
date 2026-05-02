#ifndef CONSTANT_H_
#define CONSTANT_H_

typedef unsigned short int u8;
typedef unsigned int u16;

typedef enum Type {
	EMPTY = 0,
	SAND,
	WATER,
	WALL
} Type;

typedef struct Particle {
	Type type;
	u8 x, y;
	Color kcolor;
} Particle;

void draw();
void update();
void getParticle(u8 x, u8 y);

void updateSand(u8 x, u8 y);
void updateWater(u8 x, u8 y);

const int screenWidth = 1000;
const int screenHeight = 700;
const int renderWidth = 100;
const int renderHeight = 70;

const int widthRatio = screenWidth/renderWidth;
const int heightRatio = screenHeight/renderHeight;

Type world[100][70];

#endif
