#include <stdio.h>
#include <stdlib.h>
#include <raylib.h>
#include <time.h>

void draw();
void update();
int off();
void getKeys();

const int gridHeight = 14;
const int gridWidth = 14;
const int pixelSize =  20;
const int pixelPadding = 2;
int wait = 0;

int length = 1;  //snake length
int headX, headY; //snake head pos
int dx, dy; //directions
int snakeX[100];
int snakeY[100];


#define appleCount 3

int appleX[appleCount] = { 0 };
int appleY[appleCount] = { 0 };

int off(int val) {
	return pixelPadding*val + pixelSize*val;
}

void getKeys() {
	 if (wait == 0) {
		if (IsKeyDown(KEY_W) && dy == 0) {
			dy = -1;
			dx = 0;
			wait = 1;
		} else if (IsKeyDown(KEY_S) && dy == 0) {
			dy = 1;
			dx = 0;
			wait = 1;
		} else if (IsKeyDown(KEY_A) && dx == 0) {
			dx = -1;
			dy = 0;
			wait = 1;
		} else if (IsKeyDown(KEY_D) && dx == 0) {
			dx = 1;
			dy = 0;
			wait = 1;
		}
	}
}

void update() {
	wait = 0;
	for (int i=0; i < appleCount; i++) {
		if (headX == appleX[i] && headY == appleY[i]) {
			length++;
			appleX[i] = rand()%(gridWidth-2)+1;
			appleY[i] = rand()%(gridHeight-2)+1;
		}
	}
	for (int i=1; i < length; i++) {
		if (headX == snakeX[i] && headY == snakeY[i]) {
		 CloseWindow();
		}
	}
	
	for (int i=length; i > 0; i--) {
		snakeX[i] = snakeX[i-1];
		snakeY[i] = snakeY[i-1];	
	}
	headX += dx;
	headY += dy;

	snakeX[0] = headX;
	snakeY[0] = headY;

	if (headX < 1 || headX > gridWidth - 2 || headY < 1 || headY > gridHeight - 2) {
		CloseWindow();
	}
}

void draw() {
	for (int i=1; i < gridWidth - 1; i++) {
		for (int k=1; k < gridHeight - 1; k++) {
			DrawRectangle(off(i), off(k), pixelSize, pixelSize, LIGHTGRAY);
			for (int z=0; z < appleCount; z++) {
				if (i == appleX[z] && k == appleY[z]) {
					DrawRectangle(off(i), off(k), pixelSize, pixelSize, RED);	
					break;
				}	
			}
			for (int g=0; g < length; g++) {
				if (i == snakeX[g] && k == snakeY[g]) {
					DrawRectangle(off(i), off(k), pixelSize, pixelSize, BLUE);
					break;		
				}
			}	
		}
	}
	
	DrawRectangle(pixelPadding, pixelPadding, GetScreenWidth() - pixelPadding * 2, pixelSize - pixelPadding, GRAY);
	DrawRectangle(pixelPadding, GetScreenHeight() - pixelSize, GetScreenWidth() - pixelPadding * 2, pixelSize - pixelPadding, GRAY);
	DrawRectangle(pixelPadding, pixelPadding, pixelSize - pixelPadding, GetScreenHeight() - pixelPadding * 2, GRAY);
	DrawRectangle(GetScreenWidth() - pixelSize, pixelPadding, pixelSize - pixelPadding, GetScreenHeight() - pixelPadding * 2, GRAY);
}
	

void main() {
	srand(time(NULL));
	InitWindow(gridWidth*pixelSize + (pixelPadding * (gridWidth-1)), gridHeight*pixelSize + (pixelPadding * (gridHeight-1)), "Shnake");
	SetTargetFPS(60);
	printf("\n\n\nUSE WASD TO MOVE!!!");
	printf("\n\n\nUSE ESC TO QUIT!!!");
	printf("\n\n\nTHERE IS NO WIN OR LOSE SCREEN... ITS A FEATURE!!!");
	double lasttime = GetTime();

	headX = 3;
	headY = 3;

	

	snakeX[0] = headX;
	snakeY[0] = headY;	
	

	for (int i=0; i < appleCount; i++) {
		appleX[i] = rand()%(gridWidth-2)+1;
		appleY[i] = rand()%(gridHeight-2)+1;
	}

	while (!WindowShouldClose()) {
		ClearBackground(WHITE);
		BeginDrawing();
		getKeys();
		if((GetTime() - lasttime) > 0.15) {
			update();
			lasttime = GetTime();
		}
		draw();
		EndDrawing();
	}
	CloseWindow();
}
