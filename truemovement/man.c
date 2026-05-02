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

float delta;

struct Mouse {
	Vector2 pos;
	bool down;
} mouse;

struct Player {
	Vector2 pos;
	Vector2 vel;
	Vector2 dir;
	int r;
	float angle;
} player;

struct Gun {
	Vector2 pos;
	Rectangle rect;
	float angle;
} gun;

Camera2D camera = {0};

void main() {
	InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "8008135");
	SetTargetFPS(60);

	player.pos = (Vector2){0,0};
	player.r = 20;
	player.dir = (Vector2){0,0};

	camera.target = (Vector2){0,0};
	camera.offset = (Vector2){SCREEN_WIDTH/2.0f, SCREEN_HEIGHT/2.0f};
	camera.rotation = 0.0f;
	camera.zoom = 1.0f;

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

	DrawCircleLines(player.pos.x, player.pos.y, player.r, RED);
	//DrawCircle(cos(player.angle) * 10, sin(player.angle) * 10, 5, RED);
	//DrawCircle(player.pos.x, player.pos.y, player.r, WHITE);
	DrawRectanglePro((Rectangle){player.pos.x, player.pos.y, 20, 80}, (Vector2){10, 40}, (player.angle * RAD2DEG), PURPLE);
	EndMode2D();


	DrawText(TextFormat(" Player Position: x(%f), y(%f)", player.pos.x, player.pos.y), 10, 0, 20, BLACK);
	DrawText(TextFormat(" Mouse Position: x(%f), y(%f)", mouse.pos.x, mouse.pos.y), 10, 30, 20, BLACK);
	DrawText(TextFormat(" Camera Position: x(%f), y(%f)", camera.target.x, camera.target.y), 10, 60, 20, BLACK);

	DrawText(TextFormat(" Angle(Rads): %f", player.angle), 10, 90, 20, BLACK);
	DrawText(TextFormat(" Angle(Degs): %f", player.angle * RAD2DEG), 10, 120, 20, BLACK);

	EndDrawing();
}

void update() {
	input();
	delta = GetFrameTime();

	player.dir = Vector2Normalize(player.dir);
	player.vel = Vector2Multiply(player.dir, (Vector2){4, 4});
	player.pos = Vector2Add(player.pos, player.vel);
	player.angle = atan2(mouse.pos.y - player.pos.y, mouse.pos.x - player.pos.x);

	camera.target.x = camera.target.x - (camera.target.x-player.pos.x)/7 + (GetMouseX() - SCREEN_WIDTH/2)/400;
	camera.target.y = camera.target.y - (camera.target.y-player.pos.y)/7 + (GetMouseY() - SCREEN_HEIGHT/2)/400;

	draw();
}

void input() {
	camera.zoom += ((float)GetMouseWheelMove()*0.05f);
	camera.zoom = Clamp(camera.zoom, 0.1, 2);

	player.dir = (Vector2){0,0};

	if(IsKeyDown(KEY_W)||IsKeyDown(KEY_S)||IsKeyDown(KEY_A)||IsKeyDown(KEY_D)) {

	}

	player.dir.y = IsKeyDown(KEY_S) - IsKeyDown(KEY_W);
	player.dir.x = IsKeyDown(KEY_D) - IsKeyDown(KEY_A);
}

void map() {
	int lineSpacing = 50;
	int mapSize = 10000;

	Rectangle marp = {-mapSize/2 - 1, -mapSize/2 - 1, mapSize + 1, mapSize + 1};

	DrawRectangle(-10000, -5000, 20000, 10000, WHITE);
	DrawRectangleRec(marp, WHITE);

	int i;
	for(i=0; i<mapSize/lineSpacing + 1; i++) {
		DrawLine(i*lineSpacing - mapSize/2, -mapSize/2, i*lineSpacing - mapSize/2, mapSize/2, BLUE);
		DrawLine(-mapSize/2, i*lineSpacing - mapSize/2, mapSize/2, i*lineSpacing - mapSize/2, BLUE);
	}
}
