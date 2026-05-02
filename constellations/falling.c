#include <stdio.h>
#include <raylib.h>
#include "kcolors.h"
#include <math.h>
#include <raymath.h>

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600

void update();
void initStars();
void draw();

#define NUM 1000
#define RAD 2
#define SPEED 2
#define THRESH 20

Texture2D brian;

struct Star {
	Vector2 pos;
	int angle;
} stars[NUM];

void draw() {
	DrawTexture(brian, 15, 40, WHITE);
	for(int i=0; i < NUM; i++) {
		DrawCircleV(stars[i].pos, RAD, KWHITE);	
	}
}

void main() {
	InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Falling Stars");
	SetTargetFPS(60);

	initStars();

	brian = LoadTexture("brian.png");

	while(!WindowShouldClose()) {
		BeginDrawing();
		ClearBackground(KBLACK);
		update();
		draw();
		EndDrawing();
	}
	CloseWindow();
}

void update() {
	for(int i=0; i < NUM; i++) {
		if(stars[i].pos.x + RAD <= 0) {
			stars[i].pos.x = SCREEN_WIDTH + RAD;
		} else if(stars[i].pos.x - RAD > SCREEN_WIDTH) {
			stars[i].pos.x = 0 - RAD;
		}
		if(stars[i].pos.y + RAD <= 0) {
			stars[i].pos.y = SCREEN_HEIGHT + RAD;
		} else if(stars[i].pos.y - RAD > SCREEN_HEIGHT) {
			stars[i].pos.y = 0 - RAD;
		}

		for(int tar=0; tar < NUM; tar++) {
			int distance = Vector2Distance(stars[i].pos, stars[tar].pos);
			if(distance < THRESH) {
				DrawLineV(stars[i].pos, stars[tar].pos, KWHITE);
			}
		}
	
		stars[i].pos.x += cos(stars[i].angle * DEG2RAD) * SPEED;
		stars[i].pos.y += sin(stars[i].angle * DEG2RAD) * SPEED;
	}
}

void initStars() {
	for(int i=0; i < NUM; i++) {
		stars[i].pos = (Vector2){GetRandomValue(0 + RAD, SCREEN_WIDTH - RAD), GetRandomValue(0 + RAD, SCREEN_HEIGHT - RAD)};
		stars[i].angle = GetRandomValue(0, 360);
	}
}
