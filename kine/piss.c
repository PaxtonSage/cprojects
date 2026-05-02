#include <raylib.h>
#include <raymath.h>
#include <stdio.h>
#include <math.h>
#include "bcolors.h"

void update();
void draw();

#define SCREEN_WIDTH 1200
#define SCREEN_HEIGHT 800

struct Mouse {
	int x, y;
} mouse;

struct Joint {
	Vector2 p;
	int r, d;
} joints[50];

int total = 50;

void main() {
	InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "still waiting");
	SetTargetFPS(60);

	int i;
	for(i=0; i<total; i++) {
		joints[i].p.x = 400 + i*60;
		joints[i].p.y = 500 + i*2;
		joints[i].r = 2;
		joints[i].d = 10;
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
	int i;
	for(i=0; i<total; i++) {
		if(i != 0) {
			DrawLine(joints[i-1].p.x, joints[i-1].p.y, joints[i].p.x, joints[i].p.y, C3);
		}
	}
	for(i=0; i<total; i++) {
		DrawCircle(joints[i].p.x, joints[i].p.y, joints[i].r, C2);
	}

}

void update() {
	mouse.x = GetMouseX();
	mouse.y = GetMouseY();
	joints[0].p.x = mouse.x;
	joints[0].p.y = mouse.y;

	double angle;
	int i;
	for(i=0; i<total; i++) {
		if(i != 0) {
			if(Vector2Distance(joints[i].p, joints[i-1].p) > joints[i].d || Vector2Distance(joints[i].p, joints[i-1].p) > 0) {
				angle = atan2((joints[i].p.y - joints[i - 1].p.y), (joints[i].p.x - joints[i - 1].p.x));
				joints[i].p.x = joints[i-1].p.x + cos(angle) * joints[i].d;
				joints[i].p.y = joints[i-1].p.y + sin(angle) * joints[i].d;
			}
		}
	}


}
