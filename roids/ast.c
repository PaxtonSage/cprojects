#include <stdio.h>
#include <raylib.h>
#include <raymath.h>
#include <math.h>

float d2r();
void draw();
void update();
void getInput();
void shoot();

#define maxB 15
#define maxA 5

struct Player {
	float x, y;
	float deg;
	float rad;
	int size;
	float accel;
	float maxAccel;
	float speed;
	float veloX;
	float veloY;
	int turnSpeed;
	

	Vector2 p1;
	Vector2 p2;
	Vector2 p3;
} p;

struct Bullet {
	float x, y;
	float veloX, veloY;
	int size;
	int speed;
	int life;
} bts[];

// Draw player, move player, handle inputs for velocity
// Draw asteroids, move asteroids & get initial direction, check collisions, 

float d2r(int deg) {
	return deg * M_PI/180;
}

void  main() {
	InitWindow(1200, 600, "Window");
	SetTargetFPS(60);

	p.size = 20;
	p.deg = 0;
	p.accel = 0;
	p.speed = 0;
	p.veloX = 0;
	p.veloY = 0;
	p.turnSpeed = 4;

	p.x = GetScreenWidth()/2;
	p.y = GetScreenHeight()/2;

	while(!WindowShouldClose()) {
		BeginDrawing();
		ClearBackground(LIGHTGRAY);

		getInput();
		update();
		draw();
		
		EndDrawing();
	}
}

void draw() {
	DrawTriangle(p.p2, p.p1, p.p3, BLACK);
}

void update() {
	p.rad = d2r(p.deg);

	p.p1 = (Vector2){p.x + cos(p.rad + d2r(210-180)) * p.size, p.y + sin(p.rad + d2r(210-180)) * p.size};
	p.p2 = (Vector2){p.x + cos(p.rad + d2r(330-180)) * p.size, p.y + sin(p.rad + d2r(330-180)) * p.size};
	p.p3 = (Vector2){p.x + cos(p.rad + d2r(90-180)) * p.size, p.y + sin(p.rad + d2r(90-180)) * p.size};

	p.x += p.veloX * p.speed;
	p.y -= p.veloY * p.speed;
}

void getInput() {
	if (IsKeyDown(KEY_W) && p.accel < p.maxAccel) {
		p.speed += 0.1;
		p.veloX += sin(d2r(p.deg));
		p.veloY += cos(d2r(p.deg));
		p.veloX = Clamp(p.veloX, -1, 1);
		p.veloY = Clamp(p.veloY, -1, 1);
	} else if (p.speed > 0) {
		p.speed -= 0.05;
		if (p.accel < 0) {
			p.accel = 0;
			p.veloX = 0;
			p.veloY = 0;
		}
	} 
	if (IsKeyDown(KEY_D)) {
		p.deg += p.turnSpeed;
	}
	if (IsKeyDown(KEY_A)) {
		p.deg -= p.turnSpeed;
	}
	if (IsKeyPressed(KEY_SPACE)) {
		
	}
}

void shoot() {
	struct Bullet b;
	b.x = p.x;
	b.y = p.y;
	b.veloX = 5;
	b.veloY = 5;
}
