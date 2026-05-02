#ifndef KGUI_H
#define KGUI_H

#include <raylib.h>
#include <raymath.h>

#define KGW (Color){200, 200, 200, 255}
#define KGG (Color){100, 100, 100, 255}
#define KGB (Color){20, 20, 20, 255}
#define KGA (Color){100, 100, 200, 255}
#define KGAH (Color){80, 80, 180, 255}

int kLineWidth;
int kPadding;
bool init;

typedef struct kElement {
	Vector2 pos;
	Vector2 size;
	bool showBiz;
} kElement;

typedef struct kLabel {
	Vector2 pos;
	Vector2 size;
	bool showBiz;
	char value[256];
	int font;
	int spacing;
} kLabel;

typedef struct kCheck {
	Vector2 pos;
	Vector2 size;
	kElement child;
	bool enabled;
	bool showBiz;
} kCheck;

typedef struct kSlider {
	Vector2 pos;
	Vector2 size;
	kElement child;
	int minValue, maxValue, value;
	bool showBiz;
	bool selected;
} kSlider;

typedef struct kToggle {
	Vector2 pos;
	Vector2 size;
	kElement child;
	bool enabled;
	bool showBiz;
} kToggle;

void initGui(int lineWidth, int padding);
void drawLabel(kLabel target);
void drawCheck(kCheck* target);
void drawSlider(kSlider* target);
void drawToggle(kToggle* target);
bool isHovered(Rectangle rect);

void drawLabel(kLabel target) {
	Rectangle border = (Rectangle){target.pos.x - target.size.x/2 - kLineWidth - kPadding, target.pos.y - target.size.y/2 - kLineWidth - kPadding, target.size.x + (kLineWidth + kPadding)*2, target.size.y + (kLineWidth + kPadding)*2};
	Rectangle padding = (Rectangle){target.pos.x - target.size.x/2 - kPadding, target.pos.y - target.size.y/2 - kPadding, target.size.x + kPadding*2, target.size.y + kPadding*2};	
	Rectangle content = (Rectangle){target.pos.x - target.size.x/2, target.pos.y - target.size.y/2, target.size.x, target.size.y};

	if(target.showBiz) {
		DrawRectangleRec(border, KGB);
	}
	DrawRectangleRec(padding, KGG);
	DrawRectangleRec(content, KGG);

	DrawText(target.value, target.pos.x - MeasureTextEx(GetFontDefault(), target.value, target.font, target.spacing).x/2, target.pos.y - MeasureTextEx(GetFontDefault(), target.value, target.font, target.spacing).y/2, target.font, KGW);
}

void drawSlider(kSlider* target) {
	Rectangle border = (Rectangle){target->pos.x - target->size.x/2 - kLineWidth - kPadding, target->pos.y - target->size.y/2 - kLineWidth - kPadding, target->size.x + (kLineWidth + kPadding)*2, target->size.y + (kLineWidth + kPadding)*2};
	Rectangle padding = (Rectangle){target->pos.x - target->size.x/2 - kPadding, target->pos.y - target->size.y/2 - kPadding, target->size.x + kPadding*2, target->size.y + kPadding*2};	
	Rectangle content = (Rectangle){target->pos.x - target->size.x/2, target->pos.y - target->size.y/2, target->size.x, target->size.y};

	Rectangle childBorder = (Rectangle){target->child.pos.x - target->child.size.x/2 - kLineWidth, target->child.pos.y - target->child.size.y/2 - kLineWidth, target->child.size.x + kLineWidth*2, target->child.size.y + kLineWidth*2};
	Rectangle childContent = (Rectangle){target->child.pos.x - target->child.size.x/2, target->child.pos.y - target->child.size.y/2, target->child.size.x, target->child.size.y};

	if(target->showBiz) {
		DrawRectangleRec(border, KGB);
	}
	DrawRectangleRec(padding, KGG);
	DrawRectangleRec(content, KGG);

	if(target->child.showBiz) {
		DrawRectangleRec(childBorder, KGB);
	}
	DrawRectangleRec(childContent, KGA);

	if(isHovered(border) || isHovered(childBorder)) {
		DrawRectangleRec(childContent, KGAH);

		if(IsMouseButtonPressed(0)) {
			target->selected = true;
		}
	}
	if(IsMouseButtonDown(0) && target->selected) {
		DrawRectangleRec(childContent, KGAH);
		target->child.pos.x = Clamp(GetMouseX(), (target->pos.x - target->size.x/2), (target->pos.x + target->size.x/2));

		target->value = (target->child.pos.x - (target->pos.x - target->size.x/2)) / target->size.x * target->maxValue;
	}
	if(IsMouseButtonReleased(0)) {
		target->selected = false;
	}
	target->child.pos.y = target->pos.y;
	target->child.pos.x = Clamp(target->child.pos.x, (target->pos.x - target->size.x/2), (target->pos.x + target->size.x/2));
}

void drawToggle(kToggle* target) {
	Rectangle border = (Rectangle){target->pos.x - target->size.x/2 - kLineWidth - kPadding, target->pos.y - target->size.y/2 - kLineWidth - kPadding, target->size.x + (kLineWidth + kPadding)*2, target->size.y + (kLineWidth + kPadding)*2};
	Rectangle padding = (Rectangle){target->pos.x - target->size.x/2 - kPadding, target->pos.y - target->size.y/2 - kPadding, target->size.x + kPadding*2, target->size.y + kPadding*2};	
	Rectangle content = (Rectangle){target->pos.x - target->size.x/2, target->pos.y - target->size.y/2, target->size.x, target->size.y};

	Rectangle childBorder = (Rectangle){target->child.pos.x - target->child.size.x/2 - kLineWidth, target->child.pos.y - target->child.size.y/2 - kLineWidth, target->child.size.x + kLineWidth*2, target->child.size.y + kLineWidth*2};
	Rectangle childContent = (Rectangle){target->child.pos.x - target->child.size.x/2, target->child.pos.y - target->child.size.y/2, target->child.size.x, target->child.size.y};

	if(target->showBiz) {
		DrawRectangleRec(border, KGB);
	}
	DrawRectangleRec(padding, KGG);
	DrawRectangleRec(content, KGG);

	if(target->child.showBiz) {
		DrawRectangleRec(childBorder, KGB);
	}
	DrawRectangleRec(childContent, KGA);

	if(target->enabled) {
		target->child.pos.x = target->pos.x - target->size.x/2 + target->child.size.x/2;
	} else {
		target->child.pos.x = target->pos.x + target->size.x/2 - target->child.size.x/2;
	}
	target->child.pos.y = target->pos.y;

	if(isHovered(border) || isHovered(childBorder)) {
		DrawRectangleRec(childContent, KGAH);

		if(IsMouseButtonReleased(0)) {
			target->enabled = !target->enabled;
		}
	}
}

void drawCheck(kCheck* target) {
	Rectangle border = (Rectangle){target->pos.x - target->size.x/2 - kLineWidth - kPadding, target->pos.y - target->size.y/2 - kLineWidth - kPadding, target->size.x + (kLineWidth + kPadding)*2, target->size.y + (kLineWidth + kPadding)*2};
	Rectangle padding = (Rectangle){target->pos.x - target->size.x/2 - kPadding, target->pos.y - target->size.y/2 - kPadding, target->size.x + kPadding*2, target->size.y + kPadding*2};	
	Rectangle content = (Rectangle){target->pos.x - target->size.x/2, target->pos.y - target->size.y/2, target->size.x, target->size.y};

	Rectangle childBorder = (Rectangle){target->pos.x - target->child.size.x/2 - kLineWidth, target->pos.y - target->child.size.y/2 - kLineWidth, target->child.size.x + kLineWidth*2, target->child.size.y + kLineWidth*2};
	Rectangle childContent = (Rectangle){target->pos.x - target->child.size.x/2, target->pos.y - target->child.size.y/2, target->child.size.x, target->child.size.y};

	if(target->showBiz) {
		DrawRectangleRec(border, KGB);
	}
	DrawRectangleRec(padding, KGG);
	DrawRectangleRec(content, KGG);

	if(target->enabled) {
		if(target->child.showBiz) {
			DrawRectangleRec(childBorder, KGB);	
		}
		DrawRectangleRec(childContent, KGA);
		if(isHovered(border) || isHovered(childBorder)) {
			DrawRectangleRec(childContent, KGAH);
		}
	}

	if(isHovered(border) || isHovered(childBorder)) {
		if(IsMouseButtonReleased(0)) {
			target->enabled = !target->enabled;
		}
	}
}

bool isHovered(Rectangle rect) {
	if(CheckCollisionPointRec(GetMousePosition(), rect)) {
		return true;
	} else {
		return false;
	}
}

void initGui(int lineWidth, int padding) {
	kLineWidth = lineWidth;
	kPadding = padding; 
	init = true;
}

#endif
