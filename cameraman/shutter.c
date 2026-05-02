#include <raylib.h>
#include <stdio.h>
#include <raymath.h>
#include <math.h>

void update();
void draw();
void input();
void map();

#define SCREEN_WIDTH 1200
#define SCREEN_HEIGHT 800

struct Mouse {
	Vector2 pos;
	bool down;
} mouse;

struct Player {
	int x, y;
	Vector2 vel;
	int maxSpeed;
	float speed, accel;
	int r;
	float angle;
	Vector2 armPos;
} player;

Camera2D camera = {0};

void main() {
	InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "8008135");
	SetTargetFPS(60);

	player.x = 0;
	player.y = 0;
	player.r = 20;
	player.speed = 0;
	player.accel = 0.2;
	player.maxSpeed = 4;

	camera.target = (Vector2){player.x, player.y};
	camera.offset = (Vector2){SCREEN_WIDTH/2.0f, SCREEN_HEIGHT/2.0f};
	camera.rotation = 0.0f;
	camera.zoom = 0.2f;

	while(!WindowShouldClose()) {
		update();
	}
	CloseWindow();
}

void draw() {
	BeginDrawing();
	ClearBackground(WHITE);

	BeginMode2D(camera);
	map();
	
	DrawCircle(player.x, player.y, player.r, BLACK);
	DrawCircle(player.x, player.y, player.r - 3, WHITE);
	EndMode2D();
	
	EndDrawing();
}

float delta;

void update() {
	input();
	
	delta = GetFrameTime();
	camera.target = (Vector2){player.x, player.y};

	draw();
}

void input() {
	camera.zoom += ((float)GetMouseWheelMove()*0.05f);
	camera.zoom = Clamp(camera.zoom, 0.1, 2);

	if(IsKeyDown(KEY_W)) {
		player.y--;
	}
	if(IsKeyDown(KEY_S)) {
		player.y++;
	}
	if(IsKeyDown(KEY_A)) {
		player.x--;
	}
	if(IsKeyDown(KEY_D)) {
		player.x++;
	}
}

Color light = (Color){200, 200, 200, 255};

void map() {
	int lineWidth = 1;
	int lineSpacing = 10;
	int mapSize = 500;

	Rectangle marp = {-mapSize/2 - 1, -mapSize/2 - 1, mapSize + 1, mapSize + 1};

	DrawRectangle(-5000, -5000, 10000, 10000, LIGHTGRAY);
	DrawRectangleRec(marp, WHITE);
	
	int i;
	for(i=0; i<mapSize/lineSpacing + 1; i++) {
		DrawLine(i*lineSpacing - mapSize/2, -mapSize/2, i*lineSpacing - mapSize/2, mapSize/2, light);
		DrawLine(-mapSize/2, i*lineSpacing - mapSize/2, mapSize/2, i*lineSpacing - mapSize/2, light);
	}
	DrawRectangleLinesEx(marp, lineSpacing, BLACK);
}
