#include <stdio.h>
#include <stdlib.h>
#include <raylib.h>
#include <raymath.h>
#include "kcolors.h"
#include "kvariables.h"
#include "reload.c"

int maxBullets = sizeof(bullets)/sizeof(bullets[0]);
int maxEnemies = 100;
float deltaTime;

void main() {
	InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Awh Man gosh darn it!");
	SetTargetFPS(144);

	marp.lineSpacing = 100;
	marp.size = 10000;
	marp.color1 = KLAVENDER;
	marp.color2 = KBLACK;
	marp.rect = (Rectangle){-marp.size/2, -marp.size/2, marp.size, marp.size};

	player.pos = (Vector2){0,0};
	player.vel = (Vector2){0,0};
	player.dir = (Vector2){0,0};
	player.r = 20;
	player.speed = 100;
	player.color1 = KLAVENDER;
	player.color2 = KPEACH;
	player.maxAmmo = 7;
	player.ammo = 5;

	gun.w = 3;
	gun.h = 30;
	gun.pos = (Vector2){0,0};
	gun.vel = (Vector2){0,0};
	gun.rect = (Rectangle){gun.pos.x, gun.pos.y, gun.w, gun.h};
	gun.offset = (Vector2){gun.w/2, gun.h/4};
	gun.angle = 0;
	gun.color = KPEACH;

	mouse.pos = (Vector2){0,0};

	camera.target = (Vector2){0,0};
	camera.offset = (Vector2){SCREEN_WIDTH/2.0f, SCREEN_HEIGHT/2.0f};
	camera.rotation = 0.0f;
	camera.zoom = 1.0f;

	while(!WindowShouldClose()) {
		input();
		update();
		draw();
		data();
	}
	CloseWindow();
}

void update() {
	mouse.pos = GetScreenToWorld2D(GetMousePosition(), camera);

	player.dir = Vector2Normalize(player.dir);
	player.vel = Vector2Add(Vector2Scale(player.dir, player.speed * GetFrameTime()), player.vel);
	player.pos = Vector2Add(player.pos, player.vel);
	player.angle = atan2(player.pos.y - mouse.pos.y, player.pos.x - mouse.pos.x);

	gun.pos = (Vector2){player.pos.x - cos(player.angle + (75*DEG2RAD)) * (player.r + gun.w * 2), player.pos.y - sin(player.angle + (75*DEG2RAD)) * (player.r + gun.w * 2)};
	gun.pos = Vector2Add(gun.pos, gun.vel);
	gun.rect = (Rectangle){gun.pos.x, gun.pos.y, gun.w, gun.h};
	if(Vector2Distance(mouse.pos, player.pos) > 65) {
		gun.angle = atan2(gun.pos.y - mouse.pos.y, gun.pos.x - mouse.pos.x);
	} else {
		gun.angle = player.angle - (25 * DEG2RAD);
	}

	int i;
 //CheckCollisionPointLine();
	for(i=0; i<maxBullets; i++) {
		if(bullets[i].active) {
			bullets[i].prevPos = bullets[i].pos;
			bullets[i].dir.x = -cos(bullets[i].angle) * bullets[i].speed * GetFrameTime();
			bullets[i].dir.y = -sin(bullets[i].angle) * bullets[i].speed * GetFrameTime();
			bullets[i].pos = Vector2Add(bullets[i].pos, bullets[i].dir);

			for(int k=0; k<maxEnemies; k++) {
				if(enemies[k].active) {
					if(CheckCollisionPointLine(enemies[k].pos, bullets[i].prevPos, bullets[i].pos, enemies[k].r)) {
						enemies[k].active = false;
						bullets[i].active = false;
						break;
					}
				}
			}

			if(bullets[i].pos.x > marp.size-marp.size/2 || bullets[i].pos.x < -marp.size/2 || bullets[i].pos.y > marp.size-marp.size/2 || bullets[i].pos.y < -marp.size/2) {
				bullets[i].active = false;
			}
		}
	}

	//camera.target = player.pos;  simple camera target
	camera.target.x = camera.target.x - (camera.target.x-player.pos.x)/10 + ((GetMouseX() - SCREEN_WIDTH/2) * .0025);
	camera.target.y = camera.target.y - (camera.target.y-player.pos.y)/10 + ((GetMouseY() - SCREEN_HEIGHT/2) * .0025);

	player.vel = Vector2Scale(player.vel, 0.8);
	gun.vel = Vector2Scale(gun.vel, .8);
	player.dir = (Vector2){0,0};
}

void draw() {
	BeginDrawing();
		ClearBackground(BLACK);
		BeginMode2D(camera);
			map();

			int i;
			for(i=0; i<maxBullets; i++) {
				if(bullets[i].active) {
					DrawCircleV(bullets[i].pos, bullets[i].r, bullets[i].color);
				}
			}
			for(i=0; i<maxEnemies; i++) {
				if(enemies[i].active) {
					DrawCircleV(enemies[i].pos, enemies[i].r, enemies[i].color);
				}
			}

			DrawCircleV(player.pos, player.r, player.color1);
			DrawCircleLines(player.pos.x, player.pos.y, player.r, player.color2);
			DrawCircleSector(player.pos, player.r - 5, (player.angle * RAD2DEG) - 60 + 180, (player.angle * RAD2DEG) + 60 + 180, 10, player.color2);
			DrawCircleV(player.pos, player.r - 6, player.color1);

			DrawRectanglePro(gun.rect, gun.offset, gun.angle * RAD2DEG + 90, gun.color);

		EndMode2D();
		DrawFPS(GetMouseX() + 20, GetMouseY());
		data();
	EndDrawing();
}

void spawnEnemy(int x1, int y1) {
	int i;
	for(i=0; i<maxEnemies; i++) {
		if(!enemies[i].active) {
			enemies[i].active = true;
			enemies[i].alive = true;
			enemies[i].pos.x = x1;
			enemies[i].pos.y = y1;
			enemies[i].health = 100;
			enemies[i].maxHealth = 100;
			enemies[i].armor = 1;
			enemies[i].angle = 0.0f;
			enemies[i].color = RED;
			enemies[i].r = 15;
			break;
		}
	}
}

void input() {
	camera.zoom += ((float)GetMouseWheelMove()*0.05f);
	camera.zoom = Clamp(camera.zoom, 0.1, 2);

	if(IsKeyDown(KEY_W)) {
		player.dir.y += -1;
	}
	if(IsKeyDown(KEY_S)) {
		player.dir.y += 1;
	}
	if(IsKeyDown(KEY_A)) {
		player.dir.x += -1;
	}
	if(IsKeyDown(KEY_D)) {
		player.dir.x += 1;
	}
	if(IsKeyDown(KEY_LEFT_SHIFT)) {
		player.speed = 50;
	} else {
		player.speed = 35;
	}

	if(IsMouseButtonPressed(0)) {
		if(player.ammo > 0) {
			shoot();
			player.ammo--;
		}
	}

	if(IsMouseButtonPressed(1)) {
		spawnEnemy(round(mouse.pos.x), round(mouse.pos.y));
	}
	if(IsKeyPressed(KEY_R)) {
		reload();
	}
}

void shoot() {
	int i;
	for(i=0; i<maxBullets; i++) {
		if(!bullets[i].active) {
			bullets[i].active = true;
			bullets[i].pos.x = gun.pos.x - cos(gun.angle) * gun.h * 0.7;
			bullets[i].pos.y = gun.pos.y - sin(gun.angle) * gun.h * 0.7;
			bullets[i].angle = gun.angle;
			bullets[i].speed = 1000;
			bullets[i].r = 2;
			bullets[i].color = KPEACH;
			break;
		}
	}
	gun.vel.x = cos(gun.angle) * 5;
	gun.vel.y = sin(gun.angle) * 5;
	player.vel.x += cos(gun.angle) * 2;
	player.vel.y += sin(gun.angle) * 2;
}

void map() {
	int i;
	for(i=0; i<marp.size/marp.lineSpacing + 1; i++) {
		DrawLine(i*marp.lineSpacing - marp.size/2, -marp.size/2, i*marp.lineSpacing - marp.size/2, marp.size/2, KBLACK);
		DrawLine(-marp.size/2, i*marp.lineSpacing - marp.size/2, marp.size/2, i*marp.lineSpacing - marp.size/2, KBLACK);
	}
}

void data() {
	DrawText(TextFormat("Player Position: %f, %f", player.pos.x, player.pos.y), 10, 10, 20, KBLACK);
	DrawText(TextFormat("Player Velocity: %f, %f", player.vel.x, player.vel.y), 10, 30, 20, KBLACK);
	DrawText(TextFormat("Player Angle: %f | %f", player.angle, player.angle * RAD2DEG), 10, 50, 20, KBLACK);
	DrawText(TextFormat("Camera Targer: %f, %f", camera.target.x, camera.target.y), 10, 70, 20, KBLACK);
	DrawText(TextFormat("Mouse World Position: %f, %f", mouse.pos.x, mouse.pos.y), 10, 90, 20, KBLACK);
	DrawText(TextFormat("Mouse Screen Position: %d, %d", GetMouseX(), GetMouseY()), 10, 110, 20, KBLACK);
	DrawText(TextFormat("Mouse Distance: %f", Vector2Distance(mouse.pos, player.pos)), 10, 130, 20, KBLACK);

	DrawText(TextFormat("%d/%d", player.ammo, player.maxAmmo), SCREEN_WIDTH - 130, SCREEN_HEIGHT - 60, 60, KBLACK);
}
