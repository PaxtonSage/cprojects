#include <raylib.h>
#include <raymath.h>
#include <stdio.h>
#include <math.h>
#include "bcolors.h"

void update();
void draw();
int random();

#define SCREEN_WIDTH 1200
#define SCREEN_HEIGHT 800
#define NUMB 5000

struct Berd {
	Vector2 pos;
	Vector2 dir;
	Vector2 vel;
	double angle;
} berds[NUMB];

int berdRad = 5;
int berdRange = 50;
int berdSep = 1;

void main() {
	InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "still waiting");
	SetTargetFPS(60);

	for(int i=0;i<NUMB;i++) {
		berds[i].pos.x = random(SCREEN_WIDTH);
		berds[i].pos.y = random(SCREEN_HEIGHT);
		berds[i].angle = random(360) * DEG2RAD;
		berds[i].dir.x = cos(berds[i].angle);
		berds[i].dir.y = sin(berds[i].angle);
	}

	while(!WindowShouldClose()) {
		update();
		BeginDrawing();
			ClearBackground(C1);
			draw();
			EndDrawing();
	}
	CloseWindow();
}

void draw() {
	for(int i=0;i<NUMB;i++) {
		DrawCircleV(berds[i].pos, berdRad, C2);
	}
}

void reload() {
	for(int i=0;i<NUMB;i++) {
		berds[i].pos.x = random(SCREEN_WIDTH);
		berds[i].pos.y = random(SCREEN_HEIGHT);
	}
}

void update() {
	for(int i=0;i<NUMB;i++) {
		berds[i].pos = Vector2Add(berds[i].pos, berds[i].dir);

		for(int k=0;k<NUMB;k++) {
			int a1 = atan2((berds[i].pos.y - berds[k].pos.y), (berds[i].pos.x - berds[k].pos.x));
			int a2 = atan2((berds[k].pos.y - berds[i].pos.y), (berds[k].pos.x - berds[i].pos.x));
			int dist = Vector2Distance(berds[i].pos, berds[k].pos);
			if(dist < berdRange && dist != 0) {
				berds[i].dir.x += (cos(a1) / dist) * berdSep;
				berds[i].dir.y += (sin(a1) / dist) * berdSep;
				berds[k].dir.x -= (cos(a1) / dist) * berdSep;
				berds[k].dir.y -= (sin(a1) / dist) * berdSep;
			}
		}

		berds[i].dir = Vector2Scale(berds[i].dir, 0.99f);

		if(berds[i].pos.x < 0) {
			berds[i].pos.x = SCREEN_WIDTH;
		}
		if(berds[i].pos.x > SCREEN_WIDTH) {
			berds[i].pos.x = 0;
		}
		if(berds[i].pos.y < 0) {
			berds[i].pos.y = SCREEN_HEIGHT;
		}
		if(berds[i].pos.y > SCREEN_HEIGHT) {
			berds[i].pos.y = 0;
		}
	}

	if(IsKeyPressed(KEY_R)) {
		reload();
	}
}

int random(int MAX) {
	return GetRandomValue(0, MAX);
}
