#ifndef KVARIABLES_H_
#define KVARIABLES_H_

#include <raylib.h>

#define SCREEN_WIDTH 1200
#define SCREEN_HEIGHT 800

void update();
void draw();
void input();
void map();
void data();
void shoot();
void reload();
void spawnEnemy(int x1, int y1);

struct Marp {
	int lineSpacing;
	int size;
	Color color1;
	Color color2;
	Rectangle rect;
} marp;

struct Mouse {
	Vector2 pos;
} mouse;

struct Player {
	Vector2 pos;
	Vector2 vel;
	Vector2 dir;
	int r, speed;
	float angle;
	Color color1;
	Color color2;
	int ammo, maxAmmo;
	bool isReloading;
	float reloadTime, reloadProgress;
} player;

struct Gun {
	int w, h;
	Vector2 pos;
	Vector2 vel;
	Rectangle rect;
	Vector2 offset;
	float angle;
	Color color;
} gun;

struct Bullet {
	bool active;
	Vector2 pos;
	Vector2 prevPos;
	Vector2 dir;
	int r, speed, damage;
	float angle;
	Color color;
} bullets[50];

struct Enemy {
	bool active;
	bool alive;
	int health;
	int maxHealth;
	float armor;
	Vector2 pos;
	Vector2 vel;
	int r, speed;
	float angle;
	Color color;
} enemies[100];

Camera2D camera = {0};

#endif
