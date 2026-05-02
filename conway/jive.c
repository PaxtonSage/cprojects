#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <raylib.h>

void drawCells();
void updateCells();
void drawMenu();
void updateMenu();
void updateMouse();
void randomize();

int getNeighbors(int x, int y);

#define screenWidth 1800
#define screenHeight 1000
#define ratio 10
#define renderWidth screenWidth/ratio
#define renderHeight screenHeight/ratio
#define WHOTE (Color){200, 200, 200, 255}
#define DARKWHOTE (Color){150, 150, 150, 255}

bool paused = true;
int currentFrame[renderWidth][renderHeight];
int nextFrame[renderWidth][renderHeight];

struct Mouse {
	int x;
	int y;
	int textureX;
	int textureY;
} mouse;

typedef struct menuItem {
	int type;
	int size;
	Vector2 v1;
	Vector2 v2;
	Vector2 v3;
	Vector2 v4;
	Color color;
} menuItem; //right, pause, increase, decrease

menuItem step;
menuItem pause;

void randomize() {
	int x, y;
	for(x=0;x<renderWidth;x++) {
		for(y=0;y<renderHeight;y++) {
			if(GetRandomValue(0, 1) > .8) {
				currentFrame[x][y] = 1;
			}
		}
	}
}

void main() {
	InitWindow(screenWidth, screenHeight, "cock and dick and balls");
	SetTargetFPS(30);
	

	RenderTexture2D target = LoadRenderTexture(screenWidth/ratio, screenHeight/ratio);
	Rectangle source = {0, 0, screenWidth/ratio, -screenHeight/ratio};
	Rectangle dest = {0, 0, screenWidth, screenHeight};
	Vector2 origin = {0, 0};
	float rotation = 0.0f;

	step.size = 18;
	step.v4 = (Vector2){screenWidth - step.size*2, screenHeight - 25};
	step.v1 = (Vector2){step.v4.x + cos(120 * DEG2RAD) * step.size, step.v4.y + sin(120 * DEG2RAD) * step.size};
	step.v2 = (Vector2){step.v4.x + cos(240 * DEG2RAD) * step.size, step.v4.y + sin(240 * DEG2RAD) * step.size};
	step.v3 = (Vector2){step.v4.x + cos(360 * DEG2RAD) * step.size, step.v4.y + sin(360 * DEG2RAD) * step.size};
	step.color = WHOTE;

	pause.v1 = (Vector2){32, 32};
	pause.v2 = (Vector2){screenWidth/2-pause.v1.x/2, screenHeight-pause.v1.y-(50-pause.v1.y)/2};
	pause.color = WHOTE;

	while(!WindowShouldClose()) {
		updateMouse();
		updateMenu();
		
		BeginTextureMode(target);
			ClearBackground((Color){30, 30, 30, 255});
			drawCells();
		EndTextureMode();
		
		BeginDrawing();
			ClearBackground(WHITE);
			DrawTexturePro(target.texture, source, dest, origin, rotation, WHITE);
			drawMenu();
		EndDrawing();
		if(!paused) {updateCells();}
	}
	UnloadRenderTexture(target);
	CloseWindow();
}

void drawCells() {
	int x, y;
	for(x=0;x<renderWidth;x++) {
		for(y=0;y<renderHeight;y++) {
			if(currentFrame[x][y]) {DrawPixel(x, y, WHOTE);}
		}
	}
	DrawPixel(mouse.textureX, mouse.textureY, DARKWHOTE);
}

void updateCells() {
	int n, x, y;
	for(x=0;x<renderWidth;x++) {
		for(y=0;y<renderHeight;y++) {
			n = getNeighbors(x, y);
			if(n == 3 || (currentFrame[x][y] && n == 2)) {
				nextFrame[x][y] = 1;
			} else {
				nextFrame[x][y] = 0;
			}
		}
	}
	for(x=0;x<renderWidth;x++) {
		for(y=0;y<renderHeight;y++) {
			currentFrame[x][y] = nextFrame[x][y];
			nextFrame[x][y] = 0;
		}
	}
}

void drawMenu() {
	DrawRectangle(0, screenHeight-50, screenWidth, screenHeight, (Color){10, 10, 10, 255});
	DrawTriangle(step.v2, step.v1, step.v3, step.color);
	DrawRectangleV(pause.v2, pause.v1, pause.color);
}

void updateMenu() {
	if(IsKeyPressed(KEY_SPACE)) {paused = !paused;}
	if(IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) {updateCells();}
	if(IsKeyPressed(KEY_R)) {randomize();}

	if(CheckCollisionPointTriangle((Vector2){mouse.x, mouse.y}, step.v2, step.v1, step.v3)) {
		step.color = DARKWHOTE;
		if(IsMouseButtonDown(0)) {
			step.color = DARKWHOTE;
		}
		if(IsMouseButtonPressed(0)) {
			step.color = WHOTE;
			updateCells();
			drawCells();
		}
	} else {step.color = WHOTE;}
	if(CheckCollisionPointRec((Vector2){mouse.x, mouse.y}, (Rectangle){pause.v2.x, pause.v2.y, pause.v1.x, pause.v1.y})) {
		pause.color = DARKWHOTE;
		if(IsMouseButtonDown(0)) {
			pause.color = DARKWHOTE;
		}
		if(IsMouseButtonPressed(0)) {
			paused = !paused;
			pause.color = WHOTE;
		}
	} else {pause.color = WHOTE;}
}

int getNeighbors(int x, int y) {
	int n=0;
	if(currentFrame[x-1][y-1] == 1) {
		n++;
	}
	if(currentFrame[x+1][y+1] == 1) {
		n++;
	}
	if(currentFrame[x-1][y+1] == 1) {
		n++;
	}
	if(currentFrame[x+1][y-1] == 1) {
		n++;
	}
	if(currentFrame[x-1][y] == 1) {
		n++;
	}
	if(currentFrame[x+1][y] == 1) {
		n++;
	}
	if(currentFrame[x][y-1] == 1) {
		n++;
	}
	if(currentFrame[x][y+1] == 1) {
		n++;
	}
	return n;
/**	int i, k;
	for(i=-1;i<1;i++) {
		for(k=-1;k<1;k++) {
			if(x+i > 0 && x+1 < screenWidth && y+k > 0 && y+k < screenHeight) {
				if((i!=0 && k!=0) && currentFrame[x+i][y+k] == 1) {
					n++;
					printf("%d", n);
				}	
			}
		}
	}**/
	return n;
}

void updateMouse() {
	mouse.x = GetMouseX();
	mouse.y = GetMouseY();
	mouse.textureX = round(mouse.x/ratio);
	mouse.textureY = round(mouse.y/ratio);

	if(mouse.y < screenHeight - 50 && IsMouseButtonDown(0)) {
		currentFrame[mouse.textureX][mouse.textureY] = 1;
	}
	if(mouse.y < screenHeight - 50 && IsMouseButtonDown(1)) {
		currentFrame[mouse.textureX][mouse.textureY] = 0;
	}
}
