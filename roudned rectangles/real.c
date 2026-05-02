#include <raylib.h>
#include <raymath.h>
#include <stdio.h>
#include "krime.h"

typedef struct rRect {
	int x, y;
	int width, height;
	int radius;
	Color color;
} rRect;

void update();
void draw();
void drawrRect(rRect rect);

#define SCREEN_WIDTH 1200
#define SCREEN_HEIGHT 800

struct Mouse {
	int x, y;
} mouse;

rRect uno;

void main() {
	InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Cock");
	SetTargetFPS(120);

	uno = (rRect){0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 40, ked};

	while(!WindowShouldClose()) {
		update();
		BeginDrawing();
			ClearBackground(kackground);
			draw();
		EndDrawing();
	}
	CloseWindow();
}

void draw() {
	drawrRect(uno);
}

void update() {
	mouse.x = GetMouseX();
	mouse.y = GetMouseY();

	if(IsMouseButtonDown(0)) {
		uno.x = mouse.x;
		uno.y = mouse.y;
	}
	if(IsMouseButtonDown(1)) {
		uno.width = mouse.x-uno.x;
		uno.height = mouse.y-uno.y;
	}
}

void drawrRect(rRect rect) {
	if(rect.height < 0) {
		rect.height = abs(rect.height);	
		rect.y = rect.y-rect.height;
		}
	if(rect.width < 0) {
		rect.width = abs(rect.width);
		rect.x = rect.x-rect.width;	
	}
	//if(rect.height > rect.radius*2 && rect.width > rect.radius * 2) {
	
		DrawCircle(rect.radius + rect.x, rect.radius + rect.y, rect.radius, rect.color);
		DrawCircle(-rect.radius + rect.x + rect.width, rect.radius + rect.y, rect.radius, rect.color);
		DrawCircle(rect.radius + rect.x, -rect.radius + rect.y + rect.height, rect.radius, rect.color);
		DrawCircle(-rect.radius + rect.x + rect.width, -rect.radius + rect.y + rect.height, rect.radius, rect.color);
		DrawRectangle(rect.x + rect.radius, rect.y, rect.width - rect.radius*2, rect.height, rect.color);
		DrawRectangle(rect.x, rect.y + rect.radius, rect.width, rect.height - rect.radius*2, rect.color);
	
	//}
}
