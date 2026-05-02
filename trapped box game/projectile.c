void initProjectiles() {
    for(int i=0; i<PROJ_COUNT; i++) {
        projectile[i].active = false;
    }
}

void updateProjectiles() {
    for(int i=0; i<PROJ_COUNT; i++) {
        if(projectile[i].active) {
            projectile[i].prevPos = projectile[i].pos;
            projectile[i].pos = outRad(projectile[i].pos, projectile[i].angle, projectile[i].speed * GetFrameTime());

            for(int k=0; k<ENEM_COUNT; k++) {
                if(enemy[k].active) {
                    if(CheckCollisionCircleLine(enemy[k].pos, enemy[k].size, projectile[i].prevPos, projectile[i].pos)) {
                        enemy[k].active = false;
                        projectile[i].active = false;

                        break;
                    }
                }

            }

            projectile[i].lifetime = projectile[i].lifetime - GetFrameTime();
            if(projectile[i].lifetime <= 0) {
                projectile[i].active = false;
            }
        }
    }
}

void drawProjectiles() {
    for(int i=0; i<PROJ_COUNT; i++) {
        if(projectile[i].active) {
            switch(projectile[i].shape) {
                case circle:
                    DrawCircleV(projectile[i].pos, projectile[i].size, projectile[i].color);
                    break;
                case square:
                    DrawRectangleV((Vector2){projectile[i].pos.x + projectile[i].size/2, projectile[i].pos.y + projectile[i].size/2}, (Vector2){projectile[i].size, projectile[i].size}, projectile[i].color);
                    break;
                case triangle:
                    DrawPoly(projectile[i].pos, 3, projectile[i].size, (projectile[i].angle * -180/PI) + 180, projectile[i].color);
                //case penis:
                //    DrawCircleV((Vector2){projectile[i].pos.x + cos(projectile[i].angle + (90 * PI/180))*projectile[i].size, projectile[i].pos.y - sin(projectile[i].angle + (90 * PI/180))*projectile[i].size}, projectile[i].size, projectile[i].color);
                //    DrawCircleV((Vector2){projectile[i].pos.x - cos(projectile[i].angle + (90 * PI/180))*projectile[i].size, projectile[i].pos.y + sin(projectile[i].angle + (90 * PI/180))*projectile[i].size}, projectile[i].size, projectile[i].color);
                //    DrawRectanglePro((Rectangle){projectile[i].pos.x+cos(projectile[i].angle)*5, projectile[i].pos.y+sin(projectile[i].angle)*5, projectile[i].size, projectile[i].size*5}, (Vector2){0, 0}, -projectile[i].angle*180/PI+90, projectile[i].color);
            }
        }
    }
}

void spawnProjectile(Vector2 pos, float angle, int speed, float lifetime, int size, Shape shape, Color color) {
    for(int i=0; i<PROJ_COUNT; i++) {
        if(!projectile[i].active) {
            projectile[i].active = true;
            projectile[i].prevPos = pos;
            projectile[i].pos = pos;
            projectile[i].angle = angle;
            projectile[i].lifetime = lifetime;
            projectile[i].speed = speed;
            projectile[i].color = color;
            projectile[i].shape = shape;
            projectile[i].size = size;
            break;
        }
    }
}
