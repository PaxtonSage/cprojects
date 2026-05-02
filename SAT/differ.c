#include <raylib.h>
#include <raymath.h>
#include <stdio.h>
#include <math.h>

void update();
void draw();
void drawPoly();

#define SCREEN_WIDTH 1200
#define SCREEN_HEIGHT 800

Color r = (Color){200, 70, 60, 255};
Color g = (Color){80, 180, 100, 255};
Color b = (Color){80, 100, 180, 255};
Color background = (Color){20, 15, 30, 255};

typedef struct Poly{ //Regular Polygon (same lengthed sides)
	bool active;
	Vector2 points[16];
	int radius[16];
	Vector2 center;
	int sides;
	float rotation;
	Color color;
} Poly;

Poly gons[10];
int num = 10;

Vector2 selected;

void main() {
	InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "SAT collisison");
	SetTargetFPS(60);

	gons[0].active = true;
	gons[0].center = (Vector2){100, 100};
	gons[0].sides = 4;

	gons[0].radius[0] = 50;
	gons[0].radius[1] = 100;
	gons[0].radius[2] = 50;
	gons[0].radius[3] = 50;
	gons[0].radius[4] = 50;
	gons[0].radius[5] = 50;
	gons[0].radius[6] = 50;
	gons[0].radius[7] = 50;
	gons[0].radius[8] = 50;
	gons[0].radius[9] = 50;

	gons[0].rotation = 0;
	gons[0].color = r;

	selected = gons[0].center;

	while(!WindowShouldClose()) {
		update();
		BeginDrawing();
			ClearBackground(background);
			for(int i=0; i<num; i++) {
				if(gons[i].active) {
					drawPoly(gons[i]);	
				}
			}
			EndDrawing();
	}
	CloseWindow();
}

void drawPoly(Poly poly) {
	DrawLineV(poly.center, GetMousePosition(), b);
	for(int i=0; i<poly.sides; i++) {
		if(i == poly.sides-1) {
			DrawLineV(poly.points[i], poly.points[0], poly.color);
		} else {
			DrawLineV(poly.points[i], poly.points[i+1], poly.color);	
		}
	}
}

void draw() {
	
}
int bals;
void update() {
	if(IsMouseButtonPressed(0)) {
		gons[0].sides++;
	}
	for(int i=0; i<num; i++) {
		if(gons[i].active) {
			gons[i].rotation = atan2(GetMouseY()-gons[i].center.y, GetMouseX()-gons[i].center.x);
			//gons[i].rotation = atan2(GetMouseY()-selected.y, GetMouseX()-selected.x);
		
			for(int k=0; k<gons[i].sides; k++) {
				int angle = (180 - (180*(gons[i].sides - 2)/gons[i].sides));
				gons[i].points[k].x = gons[i].center.x + (cos(angle*k*DEG2RAD + gons[i].rotation+ (angle)/2*DEG2RAD) * gons[i].radius[k]);
				gons[i].points[k].y = gons[i].center.y + (sin(angle*k*DEG2RAD + gons[i].rotation+ (angle)/2*DEG2RAD) * gons[i].radius[k]);
			}	
		}
	}
}
