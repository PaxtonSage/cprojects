#include <raylib.h>
#include <raymath.h>
#include "../kcolors.h"
#include <math.h>

void updateMouse();
void update();

#define SCREEN_WIDTH 1200
#define SCREEN_HEIGHT 800
#define RATIO 10
const int renderWidth = SCREEN_WIDTH/RATIO;
const int renderHeight = SCREEN_HEIGHT/RATIO;

struct Mouse {
	int x, y;
	int textureX, textureY;
} mouse;

struct Ball {
	int x, y, radius;
} balls[3];

void main() {
	InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "fuck man im still gay");
	SetTargetFPS(60);

	RenderTexture2D target = LoadRenderTexture(SCREEN_WIDTH/RATIO, SCREEN_HEIGHT/RATIO);
	Rectangle source = {0, 0, SCREEN_WIDTH/RATIO, -SCREEN_HEIGHT/RATIO};
	Rectangle dest = {0, 0, SCREEN_WIDTH, SCREEN_HEIGHT};
	Vector2 origin = {0, 0};
	float rotation = 0.0f;

	balls[0].x = 20;
	balls[0].y = renderHeight/2;
	balls[1].x = renderWidth-20;
	balls[1].y = renderHeight/2;

	while(!WindowShouldClose()) {
		updateMouse();
		BeginTextureMode(target);
			ClearBackground(KBLACK);
			update();
			DrawPixel(mouse.textureX, mouse.textureY, KWHITE);
		EndTextureMode();
		
		BeginDrawing();
			ClearBackground(KBLACK);
			DrawTexturePro(target.texture, source, dest, origin, rotation, WHITE);
		EndDrawing();
	}
	UnloadRenderTexture(target);
	CloseWindow();
}

void update() {
	int x, y, i, distance;
	for(x=0; x < renderWidth; x++) {
	for(y=0; y < renderHeight; y++) {
	for(i=0; i < 3; i++) {
		distance =  50 / sqrt((balls[i].x - x) * (balls[i].x - x) + (balls[i].y - y) * (balls[i].y - y));
		if(distance > 5) {DrawPixel(x, y, WHITE);}
	}
	}
	}
}

void updateMouse() {
	mouse.x = GetMouseX();
	mouse.y = GetMouseY();
	mouse.textureX = round(mouse.x/RATIO);
	mouse.textureY = round(mouse.y/RATIO);
	balls[2].x = mouse.textureX;
	balls[2].y = mouse.textureY;
}
