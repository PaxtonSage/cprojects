#include <raylib.h>
#include "../kcolors.h"
#include "constant.h"

//Basic falling particle simulation. 

int main() {
	InitWindow(screenWidth, screenHeight, "Sandy Cheeks");
	SetTargetFPS(900);

	if(screenWidth/renderWidth != screenHeight/renderHeight) {
		return -1;
	}

	RenderTexture2D target = LoadRenderTexture(renderWidth, renderHeight);
	Rectangle source = {0, 0, renderWidth, -renderHeight};
	Rectangle dest = {0, 0, screenWidth, screenHeight};
	Vector2 origin = {0, 0};
	float rotation = 0.0f;

	int cock = 0;
	
	while(!WindowShouldClose()) {
		if(cock == 2) {
			world[20][20] = WATER;
			cock = 0;	
		} else {
			cock++;
		}
		BeginTextureMode(target);
			ClearBackground(BLACK);
			draw();
			update();
		EndTextureMode();
		
		BeginDrawing();
			ClearBackground(WHITE);
			DrawTexturePro(target.texture, source, dest, origin, rotation, WHITE);
		EndDrawing();
	}
	UnloadRenderTexture(target);
	CloseWindow();
	return 0;
}

void draw() {
	for(u8 x=0; x < renderWidth; x++) {
		for(int y=renderHeight; y > 0; y--) {
			switch(world[x][y]) {
				case SAND:
					DrawPixel(x, y, YELLOW);
					break;
				case WATER:
					DrawPixel(x, y, BLUE);
					break;
				case WALL:
					DrawPixel(x, y, GRAY);
					break;
				case EMPTY:
					break;
			}
		}
	}
}

void update() {
	for(u8 x=0; x < renderWidth; x++) {
		for(int y=renderHeight-2; y > 0; y--) {
			switch(world[x][y]) {
				case SAND:
					updateSand(x, y);
					break;
				case WATER:
					updateWater(x, y);
					break;
			}
		}
	}
}

void  updateSand(u8 x, u8 y) {
	if(world[x][y+1] == EMPTY) {
		world[x][y+1] = SAND;
		world[x][y] = EMPTY;
	} else if(world[x+1][y+1] == EMPTY) {
		world[x+1][y+1] = SAND;
		world[x][y] = EMPTY;
	} else if(world[x-1][y+1] == EMPTY) {
		world[x-1][y+1] = SAND;
		world[x][y] = EMPTY;
	} else if(world[x][y+1] == WATER) {
		world[x][y+1] = SAND;
		world[x][y] = WATER;
	} else if(world[x+1][y+1] == WATER) {
		world[x+1][y+1] = SAND;
		world[x][y] = WATER;	
	} else if(world[x-1][y+1] == WATER) {
		world[x-1][y+1] = SAND;
		world[x][y] = WATER;
	}
}

void updateWater(u8 x, u8 y) {
	if(world[x][y+1] == EMPTY) {
		world[x][y+1] = WATER;
		world[x][y] = EMPTY;
	} else if(world[x+1][y+1] == EMPTY) {
		world[x+1][y+1] = WATER;
		world[x][y] = EMPTY;	
	} else if(world[x-1][y+1] == EMPTY) {
		world[x-1][y+1] = WATER;
		world[x][y] = EMPTY;
	} else if(world[x+1][y] == EMPTY) {
		world[x+1][y] = WATER;
		world[x][y] = EMPTY;
	} else if(world[x-1][y] == EMPTY) {
		world[x-1][y] = WATER;
		world[x][y] = EMPTY;
	}
}
