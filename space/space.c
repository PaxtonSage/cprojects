#include <raylib.h>
#include <math.h>
#include <stdio.h>
#include <raymath.h>

void draw();
void update();
void input();
void shoot();

struct Ship{
	int x, y;
	int rotation;
	float accel, speed, maxSpeed;
	Vector2 vel;

	int size;

	Vector2 p1;
	Vector2 p2;
	Vector2 p3;
} ship;

#define maxBullets 1000

struct Bullet{
	bool active;
	int x, y;
	int speed;
	Vector2 vel;
	int size;
} bullets[maxBullets];

void main() {
	InitWindow(1800, 1200, "Estrelar");
	SetTargetFPS(60);

	ship.x = 600;
	ship.y = 400;
	ship.size = 30;
	ship.rotation = 0;
	ship.speed = 0;
	ship.maxSpeed = 20;
	ship.accel = .2;


	while(!WindowShouldClose()) {
		input();
		update();
		draw();
	}
	CloseWindow();
}

void draw() {
	int i;
	BeginDrawing();
		ClearBackground(BLACK);

		DrawTriangleLines(ship.p2, ship.p1, ship.p3, WHITE);
		for(i=0; i < maxBullets; i++) {
			if(bullets[i].active) {
				DrawCircleLines(bullets[i].x, bullets[i].y, bullets[i].size, WHITE);
			}
		}
	EndDrawing();
}

void update() {
	ship.p1 = (Vector2){ship.x + cos(ship.rotation*DEG2RAD + DEG2RAD*(0)) * ship.size, ship.y + sin(ship.rotation*DEG2RAD + DEG2RAD*(00)) * ship.size};
	ship.p2 = (Vector2){ship.x + cos(ship.rotation*DEG2RAD + DEG2RAD*(120)) * ship.size, ship.y + sin(ship.rotation*DEG2RAD + DEG2RAD*(120)) * ship.size};
	ship.p3 = (Vector2){ship.x + cos(ship.rotation*DEG2RAD + DEG2RAD*(240)) * ship.size, ship.y + sin(ship.rotation*DEG2RAD + DEG2RAD*(240)) * ship.size};

	ship.x += ship.vel.x;
	ship.y += ship.vel.y;
	
	int i;
	for(i=0; i < maxBullets; i++) {
		if(bullets[i].active) {
			bullets[i].x += bullets[i].vel.x;
			bullets[i].y += bullets[i].vel.y;

			if(bullets[i].x < 0 || bullets[i].x > 2000 || bullets[i].y < 0 || bullets[i].y > 2000) {
				bullets[i].active = false;
			}
		}
	}
	
	ship.vel = Vector2Scale(ship.vel, 0.9);
	//ship.vel.x *= 0.95;
	//ship.vel.y *= 0.95;
}

void input() {
	if(IsKeyDown(KEY_W)) {
		if(ship.speed < ship.maxSpeed) {
			ship.speed += ship.accel;
		}
		ship.vel.x += cos(ship.rotation*DEG2RAD) * ship.speed;
		ship.vel.y += sin(ship.rotation*DEG2RAD) * ship.speed;
	} else {
		ship.speed = 0;
	}
	if(IsKeyDown(KEY_A)) {
		ship.rotation -= 4;
	}
	if(IsKeyDown(KEY_D)) {
		ship.rotation += 4;
	}

	if(IsKeyDown(KEY_SPACE)) {
		shoot();
	}
}

void shoot() {
	int i;
	for(i=0; i < maxBullets; i++) {
		if(!bullets[i].active) {
			bullets[i].size = 5;
			bullets[i].speed = 10;
			bullets[i].x = ship.x + cos(ship.rotation*DEG2RAD) * (ship.size);
			bullets[i].y = ship.y + sin(ship.rotation*DEG2RAD) * (ship.size);
			bullets[i].vel.x = cos(ship.rotation*DEG2RAD) * bullets[i].speed;
			bullets[i].vel.y = sin(ship.rotation*DEG2RAD) * bullets[i].speed;
			bullets[i].active = true;
			break;
		}
	}
}
