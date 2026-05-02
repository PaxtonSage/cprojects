#include <raylib.h>
#include <raymath.h>
#include <stdio.h>
#include <math.h>

#define MAX_POLYGONS 10
#define SCREEN_WIDTH 1200
#define SCREEN_HEIGHT 800

typedef struct Poly {
    bool active;
    Vector2 points[8];
    Vector2 center;
    int sides;
    float radius;
    float rotation;
    Color color;
} Poly;

Poly gons[MAX_POLYGONS];
int numPolygons = 3;

void InitPolygons();
void UpdatePolygons();
void DrawPolygons();
void DrawCustomPoly(Poly poly);  // Renamed to avoid conflict
bool IsColliding(Poly shape1, Poly shape2);
Vector2 Project(Vector2 axis, Poly shape);
bool IsOverlapping(Vector2 p1, Vector2 p2);
Vector2 Perpendicular(Vector2 edge);

int main() {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "SAT Collision Detection");
    SetTargetFPS(60);

    InitPolygons();

    while (!WindowShouldClose()) {
        UpdatePolygons();

        BeginDrawing();
        ClearBackground(BLACK);
        DrawPolygons();
        EndDrawing();
    }

    CloseWindow();
    return 0;
}

void InitPolygons() {
    // Initialize polygons
    gons[0].active = true;
    gons[0].center = (Vector2){100, 100};
    gons[0].sides = 3; // Triangle
    gons[0].radius = 50;
    gons[0].rotation = 0;
    gons[0].color = GREEN;

    gons[1].active = true;
    gons[1].center = (Vector2){400, 200};
    gons[1].sides = 5; // Pentagon
    gons[1].radius = 70;
    gons[1].rotation = 0;
    gons[1].color = BLUE;

    gons[2].active = true;
    gons[2].center = (Vector2){200, 600};
    gons[2].sides = 6; // Hexagon
    gons[2].radius = 20;
    gons[2].rotation = 0;
    gons[2].color = RED;
}

void UpdatePolygons() {
    if (IsKeyDown(KEY_W)) {
        gons[1].center.x = GetMouseX();
        gons[1].center.y = GetMouseY();
    }

    for (int i = 0; i < numPolygons; i++) {
        if (gons[i].active) {
            float angleIncrement = 2 * PI / gons[i].sides;
            for (int k = 0; k < gons[i].sides; k++) {
                gons[i].points[k].x = gons[i].center.x + gons[i].radius * cos(angleIncrement * k + gons[i].rotation);
                gons[i].points[k].y = gons[i].center.y + gons[i].radius * sin(angleIncrement * k + gons[i].rotation);
            }
        }
    }
}

void DrawPolygons() {
    for (int i = 0; i < numPolygons; i++) {
        if (gons[i].active) {
            DrawCustomPoly(gons[i]); // Use the renamed function
            // Check for collision with the first polygon
		    for (int k= 0; k<numPolygons; k++) {
		        if (gons[k].active) {
		            if (k!=i && IsColliding(gons[i], gons[k])) {
		                DrawCircle(200, 200, 50, WHITE); // Collision feedback
		            }
		        }
		    }
        }
    }
}

void DrawCustomPoly(Poly poly) {  // Renamed function definition
    for (int i = 0; i < poly.sides; i++) {
        int nextIndex = (i + 1) % poly.sides;
        DrawLineV(poly.points[i], poly.points[nextIndex], poly.color);
    }
}

bool IsColliding(Poly shape1, Poly shape2) {
    Vector2 axes[shape1.sides + shape2.sides];
    int axisCount = 0;

    // Get the normals for the first polygon
    for (int i = 0; i < shape1.sides; i++) {
        Vector2 edge = Vector2Subtract(shape1.points[(i + 1) % shape1.sides], shape1.points[i]);
        axes[axisCount++] = Perpendicular(edge);
    }

    // Get the normals for the second polygon
    for (int i = 0; i < shape2.sides; i++) {
        Vector2 edge = Vector2Subtract(shape2.points[(i + 1) % shape2.sides], shape2.points[i]);
        axes[axisCount++] = Perpendicular(edge);
    }

    // Check for separation along each axis
    for (int i = 0; i < axisCount; i++) {
        Vector2 axis = axes[i];
        Vector2 projection1 = Project(axis, shape1);
        Vector2 projection2 = Project(axis, shape2);

        if (!IsOverlapping(projection1, projection2)) {
            return false; // No collision
        }
    }

    return true; // Collision detected
}

Vector2 Project(Vector2 axis, Poly shape) {
    float min = Vector2DotProduct(axis, shape.points[0]);
    float max = min;

    for (int i = 1; i < shape.sides; i++) {
        float projection = Vector2DotProduct(axis, shape.points[i]);
        if (projection < min) min = projection;
        if (projection > max) max = projection;
    }

    return (Vector2){min, max};
}

bool IsOverlapping(Vector2 p1, Vector2 p2) {
    return !(p1.y < p2.x || p2.y < p1.x);
}

Vector2 Perpendicular(Vector2 edge) {
    return (Vector2){-edge.y, edge.x}; // Perpendicular vector
}
