#include <raylib.h>
#include <raymath.h>
#include "../kcolors.h"

void update();
void draw();

#define SCREEN_WIDTH 1200
#define SCREEN_HEIGHT 800
#define RATIO 10
const int renderWidth = SCREEN_WIDTH/RATIO;
const int renderHeight = SCREEN_HEIGHT/RATIO;

struct Mouse {
	int x, y;
} mouse;

void main() {
	InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "still waiting");
	SetTargetFPS(60);

	RenderTexture2D target = LoadRenderTexture(SCREEN_WIDTH/RATIO, SCREEN_HEIGHT/RATIO);
	Rectangle source = {0, 0, SCREEN_WIDTH/RATIO, -SCREEN_HEIGHT/RATIO};
	Rectangle dest = {0, 0, SCREEN_WIDTH, SCREEN_HEIGHT};
	Vector2 origin = {0, 0};
	float rotation = 0.0f; 

	while(!WindowShouldClose()) {
		update();
		BeginTextureMode(target);
			ClearBackground(KBLACK);
			draw();
		EndTextureMode();
		BeginDrawing();
			DrawTexturePro(target.texture, source, dest, origin, rotation, WHITE);
			ClearBackground(KBLACK);
		EndDrawing();
	}

	UnloadRenderTexture(target);
	CloseWindow();
}

void draw() {
	DrawCircle(mouse.x, mouse.y, 5, KWHITE);
}

void update() {
	mouse.x = round(GetMouseX()/RATIO);
	mouse.y = round(GetMouseY()/RATIO);
}
