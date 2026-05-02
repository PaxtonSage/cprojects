#ifndef GLOBALS_H
#define GLOBALS_H

//Window shit
int screenWidth;
int screenHeight;
int currentMonitor;
int monitorWidth;
int monitorHeight;
int defaultFPS;
char windowTitle[10];

//Components that you be needing (transform...)

typedef struct Entity {
    transformComponent transform;
    colliderComponent collider;
    renderComponent render;
    lifeComponent life;
} Entity;

typedef struct transformComponent {
    Vector2 pos;
    Vector2 vel;
    Vector2 acl;
    float degAngle;
    float radAngle;
} transformComponent;

typedef struct colliderComponent {

} colliderComponent;

typedef struct playerComponent {

} playerComponent;

typedef struct intelligenceComponent {

} intelligenceComponent;

typedef struct relationsComponent {
    // Entity allies[];
    // Entity neutral[];
    // Entity enemies[];
    //
    // Entity leaders[];
    // Entity slaves[];
} relationsComponent;

typedef struct renderComponent {
    Texture2D sprite;
    Color color;
} renderComponent;

typedef struct lifeComponent {
    float health;
} lifeComponent;

typedef struct inventoryComponent {

} inventoryComponent;

#endif
