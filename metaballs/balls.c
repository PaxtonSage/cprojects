#include <raylib.h>
#include <math.h>
#include <raymath.h>

void update();
void draw();

Texture2D brian;

const int screenWidth = 1000;
const int screenHeight = 600;
unsigned short int grid[1000][600];

struct Ball {
	int x, y;
	int radius;
} balls[5];

void main() {
	InitWindow(screenWidth, screenHeight, "ball in ur mouth daw");
	SetTargetFPS(60);

	brian = LoadTexture("Brian.png");

	balls[3].x = 400;
	balls[3].y = 200;

	balls[4].x = 600;
	balls[4].y = 400;

	while(!WindowShouldClose()) {
		ClearBackground(BLACK);
		BeginDrawing();
		draw();
		update();
		EndDrawing();
	}
	CloseWindow();
}

void draw() {
	DrawTexture(brian, 15, 40, WHITE);
	for(int x=0; x < screenWidth; x++) {
		for(int y=0; y < screenHeight; y++) {
			if (grid[x][y] > 200) {
				DrawPixel(x, y, (Color){255, 255, 255, Clamp(grid[x][y], 255, 255)});	
			}
			grid[x][y] = 0;
		}
	}
}

void update() {
	balls[1].x = GetMouseX();
	balls[1].y = GetMouseY(); 

	balls[0].x = cos(GetTime()) * 450 + 500;
	balls[0].y = sin(GetTime()) * 250 + 300;

	balls[2].x = cos(GetTime() + 30) * 400 + 400;
	balls[2].y = sin(GetTime() + 90) * 200 + 200;

	int distance;
	for(int i=0; i < 5; i++) {
		for(int x=0; x < screenWidth; x++) {
			for(int y=0; y < screenHeight; y++) {
				distance = 5000 / sqrt((balls[i].x - x) * (balls[i].x - x) + (balls[i].y - y) * (balls[i].y - y));
				grid[x][y] += distance;
			}
		}
	}
}
