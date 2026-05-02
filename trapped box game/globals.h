#ifndef GLOBALS_H_
#define GLOBALS_H_

#define SCREEN_WIDTH 1920
#define SCREEN_HEIGHT 1080
#define ENEM_COUNT 200
#define PART_COUNT 500
#define PROJ_COUNT 5000
#define POLE_POINTS 100
#define GLOBAL_FPS 0
#define ENEMY_SPAWN_RANGE 200

float timeElapsed;

Vector2 playerc;
Vector2 polec;
bool shotted;

Texture2D anime;

typedef enum eType {
    ranger,
    closer,
    brawler,
    shotgunner
} eType;

typedef enum eStatus {
    deciding,
    adjusting,
    moving,
    shooting
} eStatus;

typedef enum Shape {
    circle,
    square,
    triangle,
    penis
} Shape;

typedef struct Gun {
    int arcDeg;
    float distance;
    int maxDistance;
    int minDistance;
    int width;
    float velocity;
    float bounce;
    float recoil;
    int bulletCount;
    int bulletSpread;
    int bulletSize;
    int bulletMinSpeed;
    int bulletSpeed;
    float bulletLifetime;
    Color color;
    Shape shape;
    int splitWidth;
} Gun;

struct Player {
    int health;
    Vector2 pos;
    Vector2 center;
    Vector2 size;
    Vector2 dir;
    Vector2 acceleration;
    Vector2 velocity;
    float angle;
    float deg;
    float speed;
    Gun gun;
    Color color;
} player;

struct Pole {
    int health;
    Vector2 pos;
    Vector2 center;
    Vector2 size;
    int length;
    Vector2 points[POLE_POINTS];
    float segl;
} pole;

struct Mouse {
    Vector2 pos;
} mouse;

struct Enemy {
    bool active;
    int health;
    Vector2 pos;
    Vector2 velocity;
    Vector2 acceleration;
    int size;
    eStatus status;
    float angle;
    float movementAngle;
    float distance;
    float speed;
    Vector2 targetPos;
    int targetRange;
    int closeRange;
} enemy[ENEM_COUNT];

struct Particle {
    bool active;
    Vector2 pos;
    float angle;
    float speed;
    float lifetime;
    Color color;
    Shape shape;
} particle[PART_COUNT];

struct Projectile {
    bool active;
    Vector2 pos;
    Vector2 prevPos;
    int size;
    float angle;
    float speed;
    float lifetime;
    Color color;
    Shape shape;
} projectile[PROJ_COUNT];

Vector2 outRad(Vector2 input, float angle, float magnitude) {
    Vector2 output;
    output.x = Clamp(input.x - cos(angle) * magnitude, 0, SCREEN_WIDTH);
    output.y = Clamp(input.y + sin(angle) * magnitude, 0, SCREEN_HEIGHT);
    return output;
}

Gun shotgun = (Gun) {
    arcDeg: 60,
    minDistance: 10,
    maxDistance: 30,
    distance: 10,
    width: 2,
    velocity: 0,
    bounce: 150,
    recoil: 2000,
    bulletCount: 12,
    bulletSpread: 60,
    bulletSize: 2,
    bulletMinSpeed: 700,
    bulletSpeed: 800,
    bulletLifetime: 3,
    color: klue,
    shape: circle
};
Gun pistol = (Gun) {
    arcDeg: 20,
    minDistance: 10,
    maxDistance: 30,
    distance: 10,
    width: 2,
    velocity: 0,
    bounce: 5000,
    recoil: 300,
    bulletCount: 1,
    bulletSpread: 3,
    bulletSize: 20,
    bulletMinSpeed: 580,
    bulletSpeed: 600,
    bulletLifetime: 5,
    color: dkreen,
    shape: triangle
};
Gun sniper = (Gun) {
    arcDeg: 1,
    minDistance: 10,
    maxDistance: 30,
    distance: 10,
    width: 2,
    splitWidth: 40,
    velocity: 0,
    bounce: 100,
    recoil: 2000,
    bulletCount: 1,
    bulletSpread: 0,
    bulletSize: 3,
    bulletMinSpeed: 1900,
    bulletSpeed: 2000,
    bulletLifetime: 5,
    color: kreen,
    shape: square
};

void draw();
void update();
void getInput();
void debug();
void initPlayer();
void initEnemies();
void initProjectiles();
void initParticles();
void updatePlayer();
void updateEnemies();
void updateProjectiles();
void updateParticles();
void drawPlayer();
void drawEnemies();
void drawProjectiles();
void drawParticles();
void drawGun(Gun gun, Vector2 pos, int size, float angle);
void spawnProjectile(Vector2 pos, float angle, int speed, float lifetime, int size, Shape shape, Color color);
void spawnEnemy(int x, int y);
void spawnParticle();


void playerShoot();


#endif
