#include <raylib.h>

void draw();
void updateCells();
int getBours(int x, int y);

#define screenWidth 1000
#define screenHeight 700
#define ratio 10

bool paused = false;
int currentState[screenWidth/ratio][screenHeight/ratio];
int nextState[screenWidth/ratio][screenHeight/ratio];

void main() {
	InitWindow(screenWidth, screenHeight, "The Game of Chives");
	SetTargetFPS(20);

	RenderTexture2D target = LoadRenderTexture(screenWidth/ratio, screenHeight/ratio);
	Rectangle source = {0, 0, screenWidth/ratio, -screenHeight/ratio};
	Rectangle dest = {0, 0, screenWidth, screenHeight};
	Vector2 origin = {0, 0};
	float rotation = 0.0f;

	for(int x=0; x < screenWidth/ratio; x++) {
		for(int y=0; y < screenHeight/ratio; y++) {
			currentState[x][y] = 0;
			nextState[x][y] = 0;
		}
	}

	currentState[20][20] = 1;
	currentState[20][21] = 1;
	currentState[20][22] = 1;
	currentState[19][22] = 1;
	currentState[18][21] = 1;

	while(!WindowShouldClose()) {
		BeginTextureMode(target);
			ClearBackground((Color){20, 20, 20, 255});
			draw();
			if(!paused) {updateCells();}
		EndTextureMode();
		
		BeginDrawing();
			ClearBackground(WHITE);
			DrawTexturePro(target.texture, source, dest, origin, rotation, WHITE);
		EndDrawing();
	}
	UnloadRenderTexture(target);
	CloseWindow();
}

void draw() {
	for(int x=0; x < screenWidth/ratio; x++) {
		for(int y=0; y < screenHeight/ratio; y++) {
			if(currentState[x][y]) {
				DrawPixel(x, y, (Color){200, 200, 200, 255});
			}
		}
	}
}

void updateCells() {
	int neighbors;
	for(int x=0; x < screenWidth/ratio; x++) {
		for(int y=0; y < screenHeight/ratio; y++) {
			neighbors = getBours(x, y);
			if(currentState[x][y] == 1 && neighbors == 2 || neighbors == 3) {
				nextState[x][y] = 1;
			} else if(currentState[x][y] == 0 && neighbors == 3) {
				nextState[x][y] = 1;
			} else {
				nextState[x][y] = 0;
			}
		}
	}
	for(int x=0; x < screenWidth/ratio; x++) {
		for(int y=0; y < screenHeight/ratio; y++) {
			currentState[x][y] = nextState[x][y];
			nextState[x][y] = 0;
		}
	}
}

int getBours(int x, int y) {
	int niggas = 0;

	
	
	if(currentState[x-1][y-1] == 1) {
		niggas++;
	}
	if(currentState[x+1][y+1] == 1) {
		niggas++;
	}
	if(currentState[x-1][y+1] == 1) {
		niggas++;
	}
	if(currentState[x+1][y-1] == 1) {
		niggas++;
	}
	if(currentState[x-1][y] == 1) {
		niggas++;
	}
	if(currentState[x+1][y] == 1) {
		niggas++;
	}
	if(currentState[x][y-1] == 1) {
		niggas++;
	}
	if(currentState[x][y+1] == 1) {
		niggas++;
	}
	return niggas;
}
