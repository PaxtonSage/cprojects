#include <raylib.h>
#include "kgui.h"
#include <stdlib.h>
#include <stdio.h>
#include <strings.h>

void update();
void draw();

#define SCREEN_WIDTH 1200
#define SCREEN_HEIGHT 800

struct Triangle {
	float x, y;
	float deg;
	float rad;
	int size;	

	Vector2 p1;
	Vector2 p2;
	Vector2 p3;
} p;

//kToggle cum;
//kCheck jack;
kSlider red;
kSlider green;
kSlider blue;
kLabel words;

Color tri;
Color rec;
Color cir;
Color bac;
Color* selected;

float d2r(int val) {
	return val*DEG2RAD;
}

void main() {
	InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "still waiting");
	SetTargetFPS(60);

	p.size = 80;
	p.x = GetScreenWidth()/4;
	p.y = GetScreenHeight()/4;

	//cum = (kToggle){(Vector2){500, 500}, (Vector2){100, 5}, (kElement){(Vector2){0, 0}, (Vector2){10, 20}, true}, 1, 0};
	//jack = (kCheck){(Vector2){100, 100}, (Vector2){30, 30}, (kElement){(Vector2){0, 0}, (Vector2){30, 30}, false}, 1, 1};
	red = (kSlider){(Vector2){SCREEN_WIDTH/2, SCREEN_HEIGHT - 120}, (Vector2){500, 10}, (kElement){(Vector2){0, 0}, (Vector2){15, 20}, 1}, 0, 255, 0, 1, 0};
	green = (kSlider){(Vector2){SCREEN_WIDTH/2, SCREEN_HEIGHT - 80}, (Vector2){500, 10}, (kElement){(Vector2){0, 0}, (Vector2){15, 20}, 1}, 0, 255, 0, 1, 0};
	blue = (kSlider){(Vector2){SCREEN_WIDTH/2, SCREEN_HEIGHT - 40}, (Vector2){500, 10}, (kElement){(Vector2){0, 0}, (Vector2){15, 20}, 1}, 0, 255, 0, 1, 0};
	words = (kLabel){(Vector2){SCREEN_WIDTH/2, SCREEN_HEIGHT - 150}, (Vector2){150, 20}, 1, "cock", 20, 2};
	initGui(5, 0);

	selected = &bac;
	while(!WindowShouldClose()) {
		BeginDrawing();
			ClearBackground(bac);
			draw();
		EndDrawing();
	}
	CloseWindow();
}

char temp[256];
void draw() {
	p.rad = p.deg*DEG2RAD;

	p.p1 = (Vector2){p.x + cos(p.rad + d2r(210-180)) * p.size, p.y + sin(p.rad + d2r(210-180)) * p.size};
	p.p2 = (Vector2){p.x + cos(p.rad + d2r(330-180)) * p.size, p.y + sin(p.rad + d2r(330-180)) * p.size};
	p.p3 = (Vector2){p.x + cos(p.rad + d2r(90-180)) * p.size, p.y + sin(p.rad + d2r(90-180)) * p.size};
	//drawToggle(&cum);
	//drawCheck(&jack);
	drawSlider(&red);
	drawSlider(&green);
	drawSlider(&blue);
	
	strcpy(words.value, TextFormat("%d, %d, %d", red.value, green.value, blue.value));
	drawLabel(words);

	DrawTriangle(p.p2, p.p1, p.p3, tri);
	DrawRectangle(500, 200, 80, 200, rec);
	DrawCircle(800, 600, 60, cir);

	if(IsKeyPressed(KEY_T)) {
		selected = &tri;
		red.value = tri.r;
		green.value = tri.g;
		blue.value = tri.b;
	}
	if(IsKeyPressed(KEY_R)) {
		selected = &rec;
	}
	if(IsKeyPressed(KEY_C)) {
		selected = &cir;
	}
	if(IsKeyPressed(KEY_B)) {
		selected = &bac;
	}
	
	*selected = (Color){red.value, green.value, blue.value, 255};
}
