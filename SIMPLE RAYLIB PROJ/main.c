#include <raylib.h>
#include <raymath.h>

void update();
void input();
void draw();

int main() {
    InitWindow(1200, 800, "test");
    SetTargetFPS(144);

    while(!WindowShouldClose()) {
        input();
        update();
        ClearBackground(WHITE);
        BeginDrawing();

        EndDrawing();
    }
    CloseWindow();
    return 0;
}

void update() {

}

void input() {

}

void draw() {

}
