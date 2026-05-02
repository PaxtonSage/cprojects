void initEnemies() {
    for(int i=0; i<ENEM_COUNT; i++) {
        enemy[i].active = false;
    }
}

void updateEnemies() {
    for(int i=0; i<ENEM_COUNT; i++) {
        if(enemy[i].active) {

            enemy[i].distance = Vector2Distance(enemy[i].pos, player.center);

            switch(enemy[i].status) {
                case deciding:
                    enemy[i].size = 20;
                    if(enemy[i].distance > enemy[i].targetRange) {
                        enemy[i].targetPos = outRad(player.center, Vector2LineAngle(enemy[i].pos, player.center), enemy[i].targetRange);
                        enemy[i].movementAngle = Vector2LineAngle(enemy[i].pos, enemy[i].targetPos);
                        enemy[i].status = moving;
                    }
                    if(enemy[i].distance < enemy[i].closeRange) {
                        enemy[i].targetPos = outRad(player.center, Vector2LineAngle(enemy[i].pos, player.center), enemy[i].targetRange);
                        enemy[i].movementAngle = Vector2LineAngle(enemy[i].pos, enemy[i].targetPos);
                        enemy[i].status = moving;
                    } else if(enemy[i].distance <= enemy[i].targetRange) {
                        enemy[i].angle = Vector2LineAngle(enemy[i].pos, player.center);
                        enemy[i].status = shooting;
                    }
                    break;
                case adjusting:
                    break;
                case moving:
                    enemy[i].size = 10;
                    enemy[i].movementAngle = Vector2LineAngle(enemy[i].pos, enemy[i].targetPos);
                    enemy[i].pos = Vector2Add(enemy[i].pos, Vector2Scale((Vector2){cos(enemy[i].movementAngle), -sin(enemy[i].movementAngle)}, GetFrameTime()*enemy[i].speed));

                    if(Vector2Distance(enemy[i].pos, enemy[i].targetPos) < 2) {
                        enemy[i].status = deciding;
                    }
                    break;
                case shooting:
                    enemy[i].size = 20;
                    enemy[i].status = deciding;
                    break;
            }
            // enemy[i].targetPos = outRad(player.center, Vector2LineAngle(player.center, enemy[i].pos), enemy[i].targetRange);
            // enemy[i].movementAngle = Vector2LineAngle(enemy[i].pos, enemy[i].targetPos);
            // enemy[i].pos = Vector2Add(enemy[i].pos, Vector2Scale((Vector2){cos(enemy[i].movementAngle), -sin(enemy[i].movementAngle)}, GetFrameTime()*enemy[i].speed));
            //enemy[i].pos = Vector2Add(enemy[i].pos, Vector2Scale((Vector2){cos(enemy[i].movementAngle), -sin(enemy[i].movementAngle)}, GetFrameTime()*enemy[i].speed));
            // if(enemy[i].distance > enemy[i].targetRange) {
            //     enemy[i].targetPos = outRad(player.center, Vector2LineAngle(enemy[i].pos, player.center) + PI, enemy[i].targetRange - 20);
            //     enemy[i].movementAngle = Vector2LineAngle(enemy[i].pos, enemy[i].targetPos);
            // }

            // if(Vector2Equals(enemy[i].pos, enemy[i].targetPos)) {
            //     enemy[i].targetPos = (Vector2){0, 0};
            //     enemy[i].angle = Vector2LineAngle(enemy[i].pos, player.center);
            // } else {
            //     enemy[i].pos = Vector2Add(enemy[i].pos, Vector2Scale((Vector2){cos(enemy[i].movementAngle), -sin(enemy[i].movementAngle)}, GetFrameTime()*enemy[i].speed));
            // }
        }
    }
}

void drawEnemies() {
    for(int i=0; i<ENEM_COUNT; i++) {
        if(enemy[i].active) {
            DrawCircleV(enemy[i].pos, enemy[i].size, dked);
            DrawCircleV(enemy[i].pos, enemy[i].size-3, ked);
        }
    }
}

void spawnEnemy(int x, int y) {
    //int x = GetRandomValue(-1, 1) > 0 ? SCREEN_WIDTH + GetRandomValue(0, ENEMY_SPAWN_RANGE) : 0 - GetRandomValue(0, ENEMY_SPAWN_RANGE);
    //int y = GetRandomValue(-1, 1) > 0 ? SCREEN_HEIGHT + GetRandomValue(0, ENEMY_SPAWN_RANGE) : 0 - GetRandomValue(0, ENEMY_SPAWN_RANGE);
    for(int i=0; i<ENEM_COUNT; i++) {
        if(!enemy[i].active) {
            enemy[i].active = true;
            enemy[i].pos = (Vector2){x,y};
            enemy[i].health = 100;
            enemy[i].size = 20;
            enemy[i].speed = 200;
            enemy[i].targetRange = 800;
            enemy[i].closeRange = 100;
            enemy[i].status = deciding;
            break;
        }
    }
}
