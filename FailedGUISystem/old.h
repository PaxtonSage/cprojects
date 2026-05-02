#ifndef KGUI_H
#define KGUI_H

#include <raylib.h>

#define KGW (Color){200, 200, 200, 255}
#define KGG (Color){100, 100, 100, 255}
#define KGB (Color){20, 20, 20, 255}
#define KGA (Color){250, 100, 40, 255}

int kLineWidth = 4;
int kFontSize = 20;
Font kFont;

typedef struct kLabel {
	Vector2 pos;
	Vector2 size;
	char value[256];
} kLabel;

typedef struct kCheck {
	Vector2 pos;
	Vector2 size;
	bool enabled;
	char text[256];
} kCheck;

typedef struct kSlider {
	Vector2 pos;
	Vector2 size;
	int minValue, maxValue, value;
	bool isVertical;
	char text[256];
} kSlider;

typedef struct kSliderF {
	Vector2 pos;
	Vector2 size;
	float minValue, maxValue, value;
	bool isVertical;
	char text[256];
} kSliderF;

typedef struct kToggle {
	Vector2 pos;
	Vector2 size;
	bool enabled;
	char text[256];
} kToggle;

void drawLabel(kLabel target);
void drawCheck(kCheck* target);
void drawSlider(kSlider* target);
void drawSliderF(kSliderF* target);
void drawToggle(kToggle* target);
bool isHovered(Rectangle rect);

void drawLabel(kLabel target) {
	Vector2 textSize = MeasureTextEx(GetFontDefault(), target.value, kFontSize, 2);
	DrawTextEx(GetFontDefault(), target.value, (Vector2){target.pos.x - textSize.x/2, target.pos.y - textSize.y/2}, kFontSize, 2, KGB);
}

void drawCheck(kCheck* target) {
	Rectangle rect = (Rectangle){target->pos.x - (target->size.x/2), target->pos.y - (target->size.y/2), target->size.x, target->size.y};
	DrawRectangleRec(rect, KGB);
	DrawRectangleRec((Rectangle){target->pos.x - (target->size.x/2) + kLineWidth, target->pos.y - (target->size.y/2) + kLineWidth, target->size.x - kLineWidth*2, target->size.y - kLineWidth*2}, KGW);

	if(target->enabled) {
		DrawRectangleRec((Rectangle){target->pos.x - (target->size.x/2) + (kLineWidth*2), target->pos.y - (target->size.y/2) + (kLineWidth*2), target->size.x - kLineWidth*4, target->size.y - kLineWidth*4}, KGA);
	}

	if(isHovered(rect)) {
		DrawRectangleRec(rect, ColorAlpha(KGW, 0.3));
		if(IsMouseButtonPressed(0)) {
			target->enabled = !target->enabled;
		}
	}

	drawLabel((kLabel){(Vector2){target->pos.x, target->pos.y}, (Vector2){target->size.x/2, kFontSize + 4}, "abba"});
}

void drawSlider(kSlider* target) {
	float offset = target->size.x / target->maxValue;
	float posOffset = target->pos.x / target->value;
	Rectangle rect = (Rectangle){target->pos.x - (target->size.x/2), target->pos.y - (target->size.y/2), target->size.x, target->size.y};
	Rectangle slide = (Rectangle){target->value - (target->size.y/4), target->pos.y - (target->size.y/2) + kLineWidth*2, (target->size.y/2), target->size.y - kLineWidth*4};
	DrawRectangleRec(rect, KGB);
	DrawRectangleRec((Rectangle){target->pos.x - (target->size.x/2) + kLineWidth, target->pos.y - (target->size.y/2) + kLineWidth, target->size.x - kLineWidth*2, target->size.y - kLineWidth*2}, KGW);

	DrawRectangleRec(slide, KGB);
	DrawRectangleRec((Rectangle){target->pos.x - (target->size.y/4) + kLineWidth, target->pos.y - (target->size.y/2) + kLineWidth*2 + kLineWidth, (target->size.y/2) - kLineWidth*2, target->size.y - kLineWidth*4 - kLineWidth*2}, KGA);

	if(isHovered(slide)) {
		DrawRectangleRec(rect, ColorAlpha(KGW, 0.3));
		target->value = GetMouseX();
	}
}

bool isHovered(Rectangle rect) {
	if(CheckCollisionPointRec(GetMousePosition(), rect)) {
		return true;
	}
	return false;
}

#endif
