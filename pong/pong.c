#include <stdio.h>
#include <raylib.h>
#include <time.h>
#include <stdlib.h>
#include <math.h>

int screenHeight = 500;
int screenWidth = 800;
int width = 10;
int height = 100;
int distance = 0;
int ly, ry, lx, rx, ls, rs; //left and right paddles
float cx, cy, dx, dy, dir, what; //cirlce
int radius = 5;
int speed = 5;

void update();
void draw();
void ballReset();

/*
 Draw Borders, middle line


 Collision Detection
 Get Keybaord Input
 Update paddles and ball

 check if game win, update score
*/

void ballReset() {
	ly = screenHeight/2 - height/2;
	ry = screenHeight/2 - height/2;
	cx = screenWidth/2;
	cy = rand() % screenHeight;
	dir = (rand() % 10) < 5 ? -1 : 1;
	what = (rand() % 10) > 5 ? 1 : -1;
	dx = (rand() % 2 + 3);
	dy = what * (rand() % 2 + 1);

	if (rs == 3) {
		DrawText("RIGHT WINS!!!", 20, 300, 80, PINK);
	}
	if (ls == 3) {
		DrawText("LEFT WINS!!!", 20, 300, 80, PINK);
	}

	draw();
	EndDrawing();
	WaitTime(2);
	BeginDrawing();
	ClearBackground(BLACK);
	update();

}

void update() {

	if (IsKeyDown(KEY_W) && ly >= 0) {
		ly -= speed;
	}
	if (IsKeyDown(KEY_S) && ly <= screenHeight - height) {
		ly += speed;
	}
	if (IsKeyDown(KEY_UP) && ry >= 0) {
		ry -= speed;
	}
	if (IsKeyDown(KEY_DOWN) && ry <= screenHeight - height) {
		ry += speed;
	}
	if (cy - radius <= 0 || cy + radius >= screenHeight) {
		dy = -dy;	
	}
	if (cx + radius > rx && cy > ry && cy < ry + height) {
		dir = -dir;
		cx = rx - 1 - radius;
	} else if (cx - radius < lx + width && cy > ly && cy < ly + height) {
	    dir = -dir;
	    cx = lx + width + 1 + radius;	
	}
	cx += dx * dir;
	cy += dy;
	if (cx + radius < 0) {
		rs++;
		ballReset();
		if (rs == 3) {
			CloseWindow();
		}
	} else if (cx - radius >= screenWidth) {
		ls++;
		ballReset();
		if (ls == 3) {
			CloseWindow();
		}
	}
}

void draw() {
	DrawLine(screenWidth/2, 0, screenWidth/2, screenHeight, WHITE);
	DrawRectangle(lx, ly, width, height, WHITE);
	DrawRectangle(rx, ry, width, height, WHITE);
	DrawCircle(cx, cy, radius, WHITE);

	DrawText(TextFormat("%i", GetFPS()), 5, 5, 20, LIGHTGRAY);
	DrawText(TextFormat("%i", ls), (screenWidth/2) - 30, (screenHeight/2) - 10, 40, LIGHTGRAY);
	DrawText(TextFormat("%i", rs), (screenWidth/2) + 10, (screenHeight/2) - 10, 40, LIGHTGRAY);
}

void main() {
	srand(time(NULL));
	InitWindow(screenWidth, screenHeight, "Pong");
	SetTargetFPS(60);
	lx = distance;
	rx = screenWidth - (distance + width);
	ly = screenHeight/2 - height/2;
	ry = screenHeight/2 - height/2;
	cx = screenWidth/2;
	cy = rand() % screenHeight;
	dir = (rand() % 10) < 5 ? -1 : 1;
	what = (rand() % 10) > 5 ? 1 : -1;
	dx = (rand() % 2 + 3);
	dy = what * (rand() % 2 + 1);

	WaitTime(2);
	

	while (!WindowShouldClose()) {
		BeginDrawing();
		ClearBackground(DARKGRAY);
		update();
		draw();
		EndDrawing();
	}
	CloseWindow();
}
