#include <raylib.h>
#include <raymath.h>
#include <stdio.h>
#include <math.h>
#include "bcolors.h"

void update();
void draw();

#define SCREEN_WIDTH 1200
#define SCREEN_HEIGHT 800

#define COCK (Item){BLUE, 16, 16, (Vector2){0, 0}, (Vector2){80, 80}}
#define DICK (Item){RED, 32, 32, (Vector2){0, 0}, (Vector2){100, 60}}
#define PENIS (Item){GREEN, 8, 8, (Vector2){0, 0}, (Vector2){60, 60}}

typedef struct Item {
	Color color;
	int amount;
	int stackSize;
	Vector2 pos;
	Vector2 size;
} Item;

typedef struct Slot {
	Item heldItem;
	Vector2 pos;
	Vector2 size;
	Color color;
} Slot;

typedef struct Inventory {
	int rows, cols, slotSize, slotPadding;
	Vector2 pos;
	Vector2 size;
	Slot slots[5][3];
	bool autoFit;
} Inventory;
Inventory inv;
Inventory bobos;

struct Mouse {
	Item heldItem;
	Vector2 pos;
	int r;
} mouse;

void main() {
	InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "still waiting");
	SetTargetFPS(60);

	inv.rows = 3;
	inv.cols = 5;
	inv.slotSize = 120;
	inv.slotPadding = 15;
	inv.autoFit = true;
	inv.pos = (Vector2){200, 100};
	inv.size = (Vector2){(inv.cols * (inv.slotSize + inv.slotPadding)) + inv.slotPadding, (inv.rows * (inv.slotSize + inv.slotPadding)) + inv.slotPadding};

	bobos.rows = 1;
	bobos.cols = 3;
	bobos.slotSize = 80;
	bobos.slotPadding = 5;
	bobos.pos = (Vector2){0,0};
	bobos.size = (Vector2){(bobos.cols * (bobos.slotSize + bobos.slotPadding)) + bobos.slotPadding, (bobos.rows * (bobos.slotSize + bobos.slotPadding)) + bobos.slotPadding};

	for(int i=0; i<inv.cols; i++) {
		for(int k=0; k<inv.rows; k++) {
			inv.slots[i][k].size = (Vector2){inv.slotSize, inv.slotSize};
			inv.slots[i][k].pos.x = inv.pos.x + ((inv.slotPadding + inv.slotSize) * i) + inv.slotPadding;
			inv.slots[i][k].pos.y = inv.pos.y + ((inv.slotPadding + inv.slotSize) * k) + inv.slotPadding;
			inv.slots[i][k].color = C1;
		}
	}
	for(int i=0; i<bobos.cols; i++) {
		for(int k=0; k<bobos.rows; k++) {
			bobos.slots[i][k].size = (Vector2){bobos.slotSize, bobos.slotSize};
			bobos.slots[i][k].pos.x = bobos.pos.x + ((bobos.slotPadding + bobos.slotSize) * i) + bobos.slotPadding;
			bobos.slots[i][k].pos.y = bobos.pos.y + ((bobos.slotPadding + bobos.slotSize) * k) + bobos.slotPadding;
			bobos.slots[i][k].color = C1;
		}
	}

	mouse.r = 5;
	mouse.heldItem = PENIS;
	while(!WindowShouldClose()) {
		update();
		BeginDrawing();
			ClearBackground(C1);
			draw();
			EndDrawing();
	}
	CloseWindow();
}

void draw() {
	DrawRectangleV(inv.pos, inv.size, C2);
	for(int i=0; i<inv.cols; i++) {
		for(int k=0; k<inv.rows; k++) {
			DrawRectangleV(inv.slots[i][k].pos, inv.slots[i][k].size, inv.slots[i][k].color);
			DrawRectangleV(inv.slots[i][k].heldItem.pos, inv.slots[i][k].heldItem.size, inv.slots[i][k].heldItem.color);
		}
	}
	DrawRectangleV(bobos.pos, bobos.size, C2);
	for(int i=0; i<bobos.cols; i++) {
		for(int k=0; k<bobos.rows; k++) {
			DrawRectangleV(bobos.slots[i][k].pos, bobos.slots[i][k].size, bobos.slots[i][k].color);
			DrawRectangleV(bobos.slots[i][k].heldItem.pos, bobos.slots[i][k].heldItem.size, bobos.slots[i][k].heldItem.color);
		}
	}

	DrawCircleV(mouse.pos, mouse.r, C5);
	DrawRectangleV(mouse.heldItem.pos, mouse.heldItem.size, mouse.heldItem.color);
}

void update() {
	mouse.pos = GetMousePosition();
	mouse.heldItem.pos = mouse.pos;
	
	for(int i=0; i<inv.cols; i++) {
		for(int k=0; k<inv.rows; k++) {
			if(CheckCollisionCircleRec(mouse.pos, mouse.r, (Rectangle){inv.slots[i][k].pos.x, inv.slots[i][k].pos.y, inv.slots[i][k].size.x, inv.slots[i][k].size.y})) {
				inv.slots[i][k].color = ColorAlpha(C1, 0.8f);
				if(IsMouseButtonPressed(0)) {
					inv.slots[i][k].color = ColorAlpha(C1, 0.1f);
					Item copy = inv.slots[i][k].heldItem;
					inv.slots[i][k].heldItem = mouse.heldItem;
					mouse.heldItem = copy;
				}
			} else {
				inv.slots[i][k].color = C1;
			}
			inv.slots[i][k].heldItem.pos.x = inv.slots[i][k].pos.x + (inv.slots[i][k].size.x - inv.slots[i][k].heldItem.size.x)/2;
			inv.slots[i][k].heldItem.pos.y = inv.slots[i][k].pos.y + (inv.slots[i][k].size.y - inv.slots[i][k].heldItem.size.y)/2;
		}
	}
	bobos.slots[0][0].heldItem = COCK;
	bobos.slots[1][0].heldItem = DICK;
	for(int i=0; i<bobos.cols; i++) {
		for(int k=0; k<bobos.rows; k++) {
			if(CheckCollisionCircleRec(mouse.pos, mouse.r, (Rectangle){bobos.slots[i][k].pos.x, bobos.slots[i][k].pos.y, bobos.slots[i][k].size.x, bobos.slots[i][k].size.y})) {
				bobos.slots[i][k].color = ColorAlpha(C1, 0.8f);
				if(IsMouseButtonPressed(0)) {
					bobos.slots[i][k].color = ColorAlpha(C1, 0.1f);
					Item copy = bobos.slots[i][k].heldItem;
					bobos.slots[i][k].heldItem = mouse.heldItem;
					mouse.heldItem = copy;
				}
			} else {
				bobos.slots[i][k].color = C1;
			}
			bobos.slots[i][k].heldItem.pos.x = bobos.slots[i][k].pos.x + (bobos.slots[i][k].size.x - bobos.slots[i][k].heldItem.size.x)/2;
			bobos.slots[i][k].heldItem.pos.y = bobos.slots[i][k].pos.y + (bobos.slots[i][k].size.y - bobos.slots[i][k].heldItem.size.y)/2;
		}
	}
}
