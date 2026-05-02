#include <raylib.h>
#include <raymath.h>
#include <stdbool.h>

#define screenWidth 1200
#define screenHeight 800
#define boxCount 200

typedef struct {
    int l;
    int r;
    int t;
    int b;
} Bound;

typedef struct {
    Vector2 pos;
    Vector2 oldPos;
    Vector2 size;
    Vector2 vel;
    int speed;
    Color color;
    bool moveable;
    Bound cur;
    Bound old;
} Box;

Box box[boxCount] = {0};
Box *player = &box[20];

void update();
void input();
void draw();
bool boxesCollide(Box box1, Box box2);
void boxesResolve(Box *box1, Box *box2);

int main() {
    InitWindow(screenWidth, screenHeight, "test");
    SetTargetFPS(0);

    for(int i=0; i<boxCount; i++) {
        box[i].pos = (Vector2){GetRandomValue(0, screenWidth), GetRandomValue(0, screenWidth)};
        box[i].oldPos = box[i].pos;
        box[i].size = (Vector2){GetRandomValue(20, 80), GetRandomValue(20, 80)};
        box[i].vel = (Vector2){GetRandomValue(-1, 1), GetRandomValue(-1, 1)};
        box[i].speed = GetRandomValue(20, 100);
        box[i].color = WHITE;
        //box[i].moveable = GetRandomValue(0, 1) > .5 ? true:false;
        box[i].moveable = true;
        box[i].cur = (Bound){box[i].pos.x, box[i].pos.x+box[i].size.x, box[i].pos.y, box[i].pos.y+box[i].size.y};
        box[i].old = box[i].cur;
    }

    box[20] = (Box){
        pos: (Vector2){0, 0},
        oldPos: (Vector2){0, 0},
        size: (Vector2){30, 30},
        speed: 500,
        color: PINK,
        moveable: true
    };

    while(!WindowShouldClose()) {
        input();
        update();
        ClearBackground(BLACK);
        BeginDrawing();
            draw();
        EndDrawing();
    }
    CloseWindow();
    return 0;
}

void update() {
    for(int i=0; i<boxCount; i++) {
        box[i].old = box[i].cur;
        box[i].cur = (Bound){box[i].pos.x, box[i].pos.x+box[i].size.x, box[i].pos.y, box[i].pos.y+box[i].size.y};

        box[i].color = WHITE;

        if(box[i].moveable) {

            box[i].vel = Vector2Normalize(box[i].vel);
            box[i].oldPos = box[i].pos;
            box[i].pos = Vector2Add(box[i].pos, Vector2Scale(box[i].vel, GetFrameTime() * box[i].speed));
        }

        for(int k=0; k<boxCount; k++) {
            if(k!=i) {
                if(boxesCollide(box[i], box[k])) {

                    boxesResolve(&box[i], &box[k]);
                    //boxesResolve(&box[k], &box[i]);
                }
            }
        }
    }
}

void input() {
    player->vel.x = IsKeyDown(KEY_D) - IsKeyDown(KEY_A);
    player->vel.y = IsKeyDown(KEY_S) - IsKeyDown(KEY_W);
}

void draw() {
    for(int i=0; i<boxCount; i++) {
        DrawRectangleV(box[i].pos, box[i].size, box[i].color);
    }
}

void boxesResolve(Box *box1, Box *box2) {
    if(!box1->moveable) {
        return;
    }

    if(box1->cur.b >= box2->cur.t && box1->old.b < box2->old.t) {
        box1->pos.y = box2->cur.t - box1->size.y - 1;
    } else if(box1->cur.t <= box2->cur.b && box1->old.t > box2->old.b) {
        box1->pos.y = box2->cur.b + 1;
    } else if(box1->cur.r >= box2->cur.l && box1->old.r < box2->old.l) {
        box1->pos.x = box2->pos.x - box1->size.x - 1;
    } else if(box1->cur.l <= box2->cur.r && box1->old.l > box2->old.r) {
        box1->pos.x = box2->cur.r + 1;
    }
}

bool boxesCollide(Box box1, Box box2) {
    //return !(box1.pos.x > box2.pos.x + box2.size.x || box1.pos.y > box2.pos.y + box2.size.y || box1.pos.x + box1.size.x < box2.pos.x || box1.pos.y + box1.size.y < box2.pos.y);
    return !(box1.cur.l > box2.cur.r || box1.cur.t > box2.cur.b || box1.cur.r < box2.cur.l || box1.cur.b < box2.cur.t);
}
