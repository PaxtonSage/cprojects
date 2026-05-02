void initPlayer() {
    player.size = (Vector2){30, 30};
    player.angle = 0;
    player.deg = 0;
    player.health = 100;
    player.speed = 200;
    player.center = (Vector2){0, 0};
    player.pos = (Vector2){SCREEN_WIDTH/2 - player.size.x/2, SCREEN_HEIGHT/2-player.size.y/2};
    player.color = khite;

    player.gun = shotgun;

    pole.size = (Vector2){10, 10};
    pole.health = 100;
    pole.length = 100;
    pole.segl = pole.length/(POLE_POINTS-1), 1, 100;
    pole.pos = (Vector2){SCREEN_WIDTH/2 - pole.size.x/2, SCREEN_HEIGHT/2 - pole.size.y/2};
    pole.center = (Vector2){SCREEN_WIDTH/2, SCREEN_HEIGHT/2};

    pole.points[POLE_POINTS-1] = (Vector2){pole.pos.x + pole.size.x/2, pole.pos.y + pole.size.y};
    pole.points[0] = (Vector2){player.pos.x + player.size.x/2, player.pos.y + player.size.y};

    for(int i=1; i<POLE_POINTS-1; i++) {
        pole.points[i]= (Vector2){SCREEN_WIDTH/2, SCREEN_HEIGHT/2};
    }
}

void updatePoints() {
    pole.points[0] = playerc;
    for(int i=1; i<POLE_POINTS; i++) {
        float angle;
        if(Vector2Distance(pole.points[i], pole.points[i-1]) > 0) {
            angle = Vector2LineAngle(pole.points[i], pole.points[i-1]);

            pole.points[i] = outRad(pole.points[i-1], angle, pole.segl);
        }
    }


    pole.points[POLE_POINTS-1] = polec;
    for(int i=POLE_POINTS-2; i>=0; i--) {
        float angle;
        if(Vector2Distance(pole.points[i], pole.points[i+1]) > 0) {
            angle = Vector2LineAngle(pole.points[i], pole.points[i+1]);

            pole.points[i] = outRad(pole.points[i+1], angle, pole.segl);
        }
    }
}

void updatePlayer() {
    player.dir = Vector2Normalize(player.dir);
    player.angle = Vector2LineAngle(mouse.pos, player.center);
    player.deg = player.angle * 180/PI;
    player.pos = Vector2Add(player.pos, Vector2Add(Vector2Multiply(player.dir, (Vector2){GetFrameTime() * player.speed, GetFrameTime() * player.speed}), player.velocity));
    player.center = (Vector2){player.pos.x + player.size.x/2, player.pos.y + player.size.y/2};
    playerc = (Vector2){player.pos.x + player.size.x/2, player.pos.y + player.size.y/2};
    polec = (Vector2){pole.pos.x + pole.size.x/2, pole.pos.y + pole.size.y - pole.size.x/2};
    player.velocity = Vector2Scale(player.velocity, (0.98));  // * GetFrameTime()));

    if(player.gun.distance == player.gun.minDistance && shotted) { //recoil
        player.velocity = outRad(player.velocity, player.angle, -.3);
        player.gun.velocity = player.gun.bounce * GetFrameTime();
    }
    player.gun.distance = Clamp(player.gun.distance + (player.gun.velocity * GetFrameTime()), player.gun.minDistance, player.gun.maxDistance);
    player.gun.velocity += player.gun.bounce * GetFrameTime();
    if(player.gun.distance == player.gun.maxDistance) {
        shotted = false;
    }

    updatePoints();

    if(Vector2Distance(player.center, pole.center) > pole.length) {
        //player.pos.x -= cos(Vector2LineAngle(pole.center, player.center)) * (player.speed/GetFPS());      ::old movement code, kiinda shit
        //player.pos.y += sin(Vector2LineAngle(pole.center, player.center)) * (player.speed/GetFPS());
        player.center.x = pole.center.x + (cos(Vector2LineAngle(pole.center, player.center)) * pole.length);
        player.center.y = pole.center.y - (sin(Vector2LineAngle(pole.center, player.center)) * pole.length);
        player.pos.x = player.center.x - player.size.x/2;
        player.pos.y = player.center.y - player.size.y/2;


        pole.points[POLE_POINTS-1].x = playerc.x + cos(Vector2LineAngle(polec, playerc));
        pole.points[POLE_POINTS-1].y = playerc.y + sin(Vector2LineAngle(polec, playerc));
        for(int i=0; i<10; i++) {
            updatePoints();
        }
    }
}

void drawPlayer() {
    DrawCircleV(pole.center, pole.length, kackground);
    for(int i=POLE_POINTS-1; i>0; i--) {
        //DrawLineV(pole.points[i], pole.points[i-1], RED);
        DrawPixel(round(pole.points[i].x), round(pole.points[i].y), klue);
    }
    DrawRectangleV(player.pos, player.size, player.color);
    DrawRectangleV(pole.pos, pole.size, player.color);
    int size = player.size.x/2;
    drawGun(player.gun, player.center, size, player.angle);
}

void playerShoot() {
    if(player.gun.distance == player.gun.maxDistance) {
        shotted = true;
        for(int i=0; i<player.gun.bulletCount; i++) {
            float angle = GetRandomValue(-player.gun.bulletSpread/2, player.gun.bulletSpread/2);
            int speed = GetRandomValue(player.gun.bulletMinSpeed, player.gun.bulletSpeed);
            spawnProjectile(outRad(player.center, player.angle - (angle*PI/180), player.gun.distance + player.size.x/2), player.angle - angle*PI/180, speed, player.gun.bulletLifetime, player.gun.bulletSize, player.gun.shape, player.gun.color);
        }
        player.gun.velocity = -player.gun.recoil;
    }
}
