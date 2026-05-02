#include <raylib.h>

void draw();

#define SCREEN_WIDTH 1920
#define SCREEN_HEIGHT 1000


Color r = (Color){200, 70, 60, 255};
Color g = (Color){80, 180, 100, 255};
Color b = (Color){80, 100, 180, 255};

Color r2 = (Color){110, 40, 50, 255};
Color g2 = (Color){50, 100, 65, 255};
Color b2 = (Color){50, 50, 100, 255};

int cock = 1;
//Color background = (Color){10, 10, 15, 255};
Color background = (Color){20, 15, 30, 255};

void main() {
	SetConfigFlags(FLAG_MSAA_4X_HINT);

	InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "still waiting");
	SetTargetFPS(60);

	while(!WindowShouldClose()) {
		BeginDrawing();
			ClearBackground(background);
			draw();
		EndDrawing();
	}
	CloseWindow();
}
int lineW = 8;
void draw() {
	if(IsMouseButtonDown(0)) {
		r = (Color){200, 70, 60, 255};
		g = (Color){80, 180, 100, 255};
		b = (Color){80, 100, 180, 255};

	} else {
		r = (Color){255, 70, 60, 255};
		g = (Color){50, 210, 90, 255};
		b = (Color){70, 120, 200, 255};
	}

	DrawRectangle(SCREEN_WIDTH/2 - 40 - 300 - lineW, 200 - lineW, 80 + lineW*2, 80+lineW*2, ColorAlpha(r, 0.5));
	DrawRectangle(SCREEN_WIDTH/2 - 40 - 300, 200, 80, 80, r);
	DrawRectangle(SCREEN_WIDTH/2 - 40, 200, 80, 80, g);
	DrawRectangle(SCREEN_WIDTH/2 - 40 + 300 - lineW, 200 - lineW, 80 + lineW*2, 80+lineW*2, ColorAlpha(b, 0.5));
	DrawRectangle(SCREEN_WIDTH/2 - 40 + 300, 200, 80, 80, b);

	DrawCircle(SCREEN_WIDTH/2 - 300, SCREEN_HEIGHT/2, 40, b);
	DrawCircle(SCREEN_WIDTH/2, SCREEN_HEIGHT/2, 40, r);
	DrawCircle(SCREEN_WIDTH/2 + 300, SCREEN_HEIGHT/2, 40 + lineW, ColorAlpha(g, 0.5));
	DrawCircle(SCREEN_WIDTH/2 + 300, SCREEN_HEIGHT/2, 40, g);

	DrawRectangleLines(SCREEN_WIDTH/2 - 40 - 300, SCREEN_HEIGHT - 275, 80, 80, g);
	DrawRectangleLines(SCREEN_WIDTH/2 - 40, SCREEN_HEIGHT - 275, 80, 80, b);
	DrawRectangleLines(SCREEN_WIDTH/2 - 40 + 300, SCREEN_HEIGHT - 275, 80, 80, r);

	DrawCircleLines(300, SCREEN_HEIGHT/2 - 300, 40, b);
	DrawCircleLines(300, SCREEN_HEIGHT/2, 40, g);
	DrawCircleLines(300, SCREEN_HEIGHT/2 + 300, 40, r);

	DrawCircle(SCREEN_WIDTH - 300, SCREEN_HEIGHT/2 - 300, 40, r);
	DrawCircle(SCREEN_WIDTH - 300, SCREEN_HEIGHT/2, 40, b);
	DrawCircle(SCREEN_WIDTH - 300, SCREEN_HEIGHT/2 + 300, 40, g);

	DrawCircle(SCREEN_WIDTH - 300, SCREEN_HEIGHT/2 - 300, 40 - lineW, background);
	DrawCircle(SCREEN_WIDTH - 300, SCREEN_HEIGHT/2, 40 - lineW, background);
	DrawCircle(SCREEN_WIDTH - 300, SCREEN_HEIGHT/2 + 300, 40 - lineW, background);
}
