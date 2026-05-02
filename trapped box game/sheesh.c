#include <stdio.h>
#include <raylib.h>
#include <raymath.h>
#include <krime.h>
#include <math.h>
#include <stdbool.h>
#include "globals.h"
#include "player.c"
#include "enemy.c"
#include "particle.c"
#include "projectile.c"

int main() {
    // SCREEN_WIDTH = GetMonitorWidth(1);
    // SCREEN_HEIGHT = GetMonitorHeight(1);
    //SetConfigFlags(FLAG_FULLSCREEN_MODE);
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "creamy surprise");
    SetTargetFPS(GLOBAL_FPS);

    initPlayer();
    initEnemies();
    initProjectiles();
    initParticles();

    anime = LoadTexture("anime1.jpg");

    while(!WindowShouldClose()) {
        update();
        BeginDrawing();
            ClearBackground(kackground);
            draw();
        EndDrawing();

        debug();
    }
    CloseWindow();
    return 0;
}

int spawnTime = 0;
void update() {
    getInput();
    updatePlayer();
    updateEnemies();
    updateProjectiles();

    timeElapsed += GetFrameTime();
    if(timeElapsed > spawnTime + 1) {
        spawnTime = timeElapsed;
        spawnEnemy(GetRandomValue(0, SCREEN_WIDTH), GetRandomValue(0, SCREEN_HEIGHT));
    }
}

void draw() {
    drawPlayer();
    drawEnemies();
    drawProjectiles();
    drawParticles();

    DrawTextureEx(anime, (Vector2){50, 50}, 0, .1, Fade(PURPLE, .2));
}

void getInput() {
    mouse.pos = GetMousePosition();
    if(IsMouseButtonPressed(0)) {
        playerShoot();
    }
    if(IsMouseButtonPressed(1)) {
        spawnEnemy(mouse.pos.x, mouse.pos.y);
    }
    if(IsKeyDown(KEY_LEFT_SHIFT)) {
        player.speed = 300;
    } else {
        player.speed = 200;
    }

    if(IsKeyPressed(KEY_ONE)) {
        player.gun = pistol;
        shotted = false;
    } else if(IsKeyPressed(KEY_TWO)) {
        player.gun = shotgun;
        shotted = false;
    } else if(IsKeyPressed(KEY_THREE)) {
        player.gun = sniper;
        shotted = false;
    }

    player.dir.x = IsKeyDown(KEY_D) - IsKeyDown(KEY_A);
    player.dir.y = IsKeyDown(KEY_S) - IsKeyDown(KEY_W);
}

void drawGun(Gun gun, Vector2 pos, int size, float angle) {
    if(!gun.splitWidth) {
        gun.splitWidth = 1;
    }
    for(int i=0; i<gun.arcDeg; i++) {
        for(int k=0; k<gun.splitWidth; k++) {
                DrawCircleV(outRad(pos, (angle - ((gun.arcDeg/2)*PI/180)) + (i*PI/180), gun.distance + size + k), gun.width, gun.color);
        }
    }
}

bool pdebug = 0;
bool gdebug = 0;
bool poledebug = 0;
bool gundebug = 1;
void debug() {
    int sp = 0;
    int sp2 = 0;
    int jump = 25;
    int x = 20;
    int x2 = SCREEN_WIDTH - 200;
    int y = 20;
    int size = 20;
    if(pdebug) {
        DrawText(TextFormat("PLAYER DEBUG\n"), x, y+sp, size, khite);
        sp += jump;
        DrawText(TextFormat("pos:%f, %f\n", player.pos.x, player.pos.y), x, y+sp, size, khite);
        sp += jump;
        DrawText(TextFormat("angle:%f\n", player.angle), x, y+sp, size, khite);
        sp += jump;
        DrawText(TextFormat("health:%d\n", player.health), x, y+sp, size, khite);
        sp += jump;
        DrawText(TextFormat("horizontal:%d\n", IsKeyDown(KEY_A) - IsKeyDown(KEY_D)), x, y+sp, size, khite);
        sp += jump;
        DrawText(TextFormat("vertical:%d\n", IsKeyDown(KEY_W) - IsKeyDown(KEY_S)), x, y+sp, size, khite);
        sp += jump;
        sp += jump;
        sp += jump;
        sp += jump;
    }

    if(poledebug) {
        DrawText(TextFormat("POLE DEBUG\n"), x, y+sp, size, khite);
        sp += jump;
        DrawText(TextFormat("pos:%f, %f\n", pole.pos.x, pole.pos.y), x, y+sp, size, khite);
        sp += jump;
        DrawText(TextFormat("distance:%f\n", Vector2Distance(polec, playerc)), x, y+sp, size, khite);
        sp += jump;
        DrawText(TextFormat("angle:%f\n", atan2(pole.pos.y - player.pos.y, pole.pos.x - player.pos.x)), x, y+sp, size, khite);
        sp += jump;
        DrawText(TextFormat("segments:%d\n", POLE_POINTS), x, y+sp, size, khite);
        sp += jump;
        DrawText(TextFormat("segment length:%d\n", pole.segl), x, y+sp, size, khite);
        sp += jump;
    }

    if(gdebug) {
        DrawText(TextFormat("GENERAL DEBUG\n"), x2, y+sp2, size, khite);
        sp2 += jump;
        DrawText(TextFormat("FPS:%d\n", GetFPS()), x2, y+sp2, size, khite);
        sp2 += jump;
        DrawText(TextFormat("Time Elapsed:%3.2f\n", timeElapsed), x2, y+sp2, size, khite);
        sp2 += jump;
    }

    if(gundebug) {
        DrawText("Press 1 to select pistol\n", x, y+sp, size, khite);
        sp += jump;
        DrawText("Press 2 to select shotgun\n", x, y+sp, size, khite);
        sp += jump;
        DrawText("Press 3 to select sniper\n", x, y+sp, size, khite);
        sp += jump;
        sp += jump;
        sp += jump;
        sp += jump;
        sp += jump;
        DrawText(TextFormat("Press esc to exit\n"), x2, y+sp2, size, khite);
        sp2 += jump;
    }
}
