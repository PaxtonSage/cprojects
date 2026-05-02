#include <raylib.h>
#include <raymath.h>
#include <stdio.h>

void update();
void draw();

#define SCREEN_WIDTH 1200
#define SCREEN_HEIGHT 800

struct Mouse {
	int x, y;
} mouse;

void main() {
	InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "still waiting");
	SetTargetFPS(60);

	while(!WindowShouldClose()) {
		update();
		BeginDrawing();
			ClearBackground(WHITE);
			draw();
			EndDrawing();
	}
	CloseWindow();
}

void draw() {

}

void update() {
	mouse.x = GetMouseX();
	mouse.y = GetMouseY();
}
