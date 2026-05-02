#include <stdio.h>
#include <raylib.h>
#include <math.h>
#include <raymath.h>
#include <stdbool.h>

void main();
void draw();
void update();
void spawnParticle(Vector2 position, Vector2 velocity);

#define SCREEN_WIDTH 600
#define SCREEN_HEIGHT 800
#define KBLACK (Color) {40, 40, 70, 255}
#define KWHITE (Color) {250, 245, 240, 255}
#define KPEACH (Color) {240, 210, 170, 255}
#define KPINK (Color) {200, 160, 165, 255}
#define KLAVENDER (Color) {140, 110, 155, 255}
#define KPURPLE (Color) {75, 80, 125, 255}

#define G 0.2

#define MAX_WORKS 20
#define MAX_PARTICLES 1000
#define MAX_PER 80
#define MIN_PER 40

double timE;

struct Launcher {
	int x, y;
	int width, height;
	int rotation;
	Vector2 origin;
	Rectangle rect;
} launcher;

struct Firework {
	Vector2 position;
	Vector2 velocity;
	Vector2 acceleration;
	float lifetime;
	bool active;
	
	int radius;
	Color color;
} works[MAX_WORKS];

struct Particle {
	Vector2 position;
	Vector2 velocity;
	Vector2 acceleration;
	float lifetime;
	bool active;
	
	int radius;
	Color color;
} parts[MAX_PARTICLES];

void main() {
	InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Fireworks");
	SetTargetFPS(60);
	timE = GetTime();

	launcher.width = 20;
	launcher.height = 40;
	launcher.x = SCREEN_WIDTH/2;
	launcher.y = SCREEN_HEIGHT;
	launcher.rect = (Rectangle){launcher.x, launcher.y, launcher.width, launcher.height};
	launcher.origin = (Vector2){launcher.width/2, launcher.height};
	launcher.rotation = 0;

	for(int i=0; i < MAX_WORKS; i++) {
		works[i].radius = 5;
		works[i].color = KPEACH;
	}


	while (!WindowShouldClose()) {
		BeginDrawing();
		ClearBackground(KBLACK);
		update();
		draw();
		EndDrawing();
	}
	CloseWindow();
}

void draw() {
	for(int i=0; i < MAX_WORKS; i++) {
		if(works[i].active) DrawCircleV(works[i].position, works[i].radius, works[i].color);	
	}
	for(int i=0; i < MAX_PARTICLES; i++) {
		if(parts[i].active) DrawCircleV(parts[i].position, parts[i].radius, parts[i].color);
	}
	
	DrawRectanglePro(launcher.rect, launcher.origin, launcher.rotation - 90, KPURPLE);
	DrawCircle(launcher.x, launcher.y, 20, KPURPLE);
}

void update() {
	launcher.rotation = Clamp((atan2(launcher.y - GetMouseY(), launcher.x - GetMouseX()) * RAD2DEG), 30, 150);
	
	
	if(IsMouseButtonPressed(0)) {
		for(int i=0; i < MAX_WORKS; i++) {
			if(!works[i].active) {
				works[i].active = true;
				works[i].lifetime = GetRandomValue(70, 80);
				works[i].position = (Vector2){launcher.x, launcher.y};
				works[i].acceleration = (Vector2){cos(launcher.rotation * DEG2RAD) * Clamp(sqrt(2 * G * (SCREEN_HEIGHT - GetMouseY())), 10, 18), sin(launcher.rotation*DEG2RAD) * Clamp(sqrt(2 * G * (SCREEN_HEIGHT - GetMouseY())), 10, 18 )};	
				break;
			}
		}
	}

	for(int i=0; i < MAX_WORKS; i++) {
		if(works[i].active) {
			if (works[i].position.x + works[i].radius >= SCREEN_WIDTH || works[i].position.x - works[i].radius <= 0) works[i].acceleration.x *= -1;
			if (works[i].position.y + works[i].radius >= SCREEN_HEIGHT) {
				 works[i].position.y = SCREEN_HEIGHT - works[i].radius;
				 works[i].acceleration.y *= -1;
			}
		
			works[i].acceleration.y -= G;
	
			works[i].velocity.x = works[i].acceleration.x;
			works[i].velocity.y = works[i].acceleration.y;

			works[i].position.x -= works[i].velocity.x;
			works[i].position.y -= works[i].velocity.y;

			works[i].lifetime--;
			if(works[i].lifetime <= 0) {
				spawnParticle(works[i].position, works[i].velocity);
				works[i].active = false;
				works[i].lifetime = 0;
			}
		}
	}
	
	for(int i=0; i < MAX_PARTICLES; i++) {
		if(parts[i].active) {
			if (parts[i].position.x + parts[i].radius >= SCREEN_WIDTH || parts[i].position.x - parts[i].radius <= 0) parts[i].acceleration.x *= -1;
			if (parts[i].position.y + parts[i].radius >= SCREEN_HEIGHT) {
				 parts[i].position.y = SCREEN_HEIGHT - parts[i].radius * 2;
				 parts[i].acceleration.y *= -1/1.5;
			}
		
			parts[i].acceleration.y -= G/12;
			parts[i].acceleration.x *= .99;
	
			parts[i].velocity.x = parts[i].acceleration.x;
			parts[i].velocity.y = parts[i].acceleration.y;

			parts[i].position.x -= parts[i].velocity.x;
			parts[i].position.y -= parts[i].velocity.y;

			parts[i].lifetime--;
			if(parts[i].lifetime <= 0) {
				parts[i].active = false;
			}
		}
	}
	
}

void spawnParticle(Vector2 position, Vector2 velocity) {
	int quantity = GetRandomValue(MIN_PER, MAX_PER);
	float intensity;
	for(int num=0; num < quantity; num++) {
		for(int i=0; i < MAX_PARTICLES; i++) {
			if(!parts[i].active) {
				intensity = GetRandomValue(1, 2)/2;
				parts[i].position = position;
				switch(GetRandomValue(0,5)) {
					case 0:
						parts[i].color = KWHITE;
						break;
					case 1:
						parts[i].color = KPINK;
						break;
					case 2:
						parts[i].color = KPEACH;
						break;
					case 3:
						parts[i].color = KLAVENDER;
						break;
					case 4:
						parts[i].color = KPURPLE;
						break;
				};
				works[i].lifetime = GetRandomValue(50, 80);
				parts[i].acceleration = (Vector2){(cos((GetRandomValue(0, 360) * DEG2RAD)) * intensity) + velocity.x/8, (sin((GetRandomValue(0, 360) * DEG2RAD)) * intensity) + velocity.y/8};
				parts[i].radius = GetRandomValue(1, 2);
				parts[i].active = true;
				break;
			}
		}
	}
}
