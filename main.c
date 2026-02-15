#include "raylib/include/raylib.h"
#include "raylib/include/raymath.h"
#include <stdlib.h>
#include <time.h>

#define CARR_VEC_IMPLEMENTATION
#include "vec.h"

#define SCREEN_X 25
#define SCREEN_Y 65
#define SCREEN_WIDTH  1694
#define SCREEN_HEIGHT 1340
#define SCREEN_CENTER (Vector2) { .x = SCREEN_WIDTH / 2.0, .y = SCREEN_HEIGHT / 2.0 }

#define TRAIL_POINTS 200

#define BIG_G 5

#define SUN_MASS 100000

#define MAX_SPEED  17
#define MIN_RADIUS 15
#define MAX_RADIUS 75
#define MIN_MASS   99
#define MAX_MASS   100

// essa seed foi boa: 1771017059

Color colors[] = {
    LIGHTGRAY,
    GRAY,
    DARKGRAY,
    YELLOW,
    GOLD,
    ORANGE,
    PINK,
    RED,
    MAROON,
    GREEN,
    LIME,
    DARKGREEN,
    SKYBLUE,
    BLUE,
    DARKBLUE,
    PURPLE,
    VIOLET,
    DARKPURPLE,
    BEIGE,
    BROWN,
    DARKBROWN,
};

typedef struct {
    Vector2* items;
    size_t   len;
    size_t   cap;
} Trail;

typedef struct {
    Vector2 pos;
    Vector2 vel;
    Vector2 acc;
    float   mass;
    float   radius;
    Color   color;
    Trail   trail;
} Body;

typedef struct {
    Body*  items;
    size_t len;
    size_t cap;
} System;

System THE_SYSTEM;

Vector2 Vector2Random(int max_x, int max_y)
{
    return (Vector2) {
        .x = rand() % max_x,
        .y = rand() % max_y,
    };
}

void system_init();
void system_update();

void body_print(Body b);
void body_update(Body *b);
void body_draw(Body b);
void body_attract(Body* b, Body other);

Vector2 orbital_velocity(Vector2 pos);

void system_init()
{
    time_t seed = time(NULL);
    srand(seed);
    printf("CIDÃO DA PADARIA: %zu\n", seed);

    vec_init(&THE_SYSTEM);
    vec_realloc(&THE_SYSTEM);

    Trail t; vec_init(&t); vec_realloc(&t);
    Body THE_SUN = (Body){
        .pos    = (Vector2){ .x = SCREEN_WIDTH / 2.0, .y = SCREEN_HEIGHT / 2.0 },
        .vel    = Vector2Zero(),
        .radius = 150,
        .mass   = SUN_MASS,
        .color  = ORANGE,
        .trail  = t,
    };
    vec_append(&THE_SYSTEM, THE_SUN);
    

    for (int i = 0; i < 100; ++i) {
        Vector2 p = Vector2Random(SCREEN_WIDTH * 10, SCREEN_HEIGHT * 10);
        Vector2 v = orbital_velocity(p);
        float rad = rand() % (MAX_RADIUS - MIN_RADIUS) + MIN_RADIUS;
        Trail t; vec_init(&t); vec_realloc(&t);
        Body b = (Body) {
            .pos    = p,
            .vel    = v,
            .radius = rad,
            .mass   = rand() % (MAX_MASS - MIN_MASS) + MIN_MASS,
            .color  = colors[rand() % (sizeof(colors) / sizeof(Color))],
            .trail  = t,
        };
        vec_append(&THE_SYSTEM, b);
    }
}

Vector2 orbital_velocity(Vector2 pos)
{
    Vector2 delta_s = Vector2Subtract(pos, SCREEN_CENTER);
    Vector2 r_dir = Vector2Normalize(delta_s);
    float r = Vector2Length(delta_s);
    float v = sqrt(BIG_G * SUN_MASS / r);
    return Vector2Scale(Vector2Rotate(r_dir, PI / 2), v);
}


void system_update()
{
    for (size_t i = 0; i < THE_SYSTEM.len; ++i) {
        Body* self = &THE_SYSTEM.items[i];
        self->acc = Vector2Zero();
        for (size_t j = 0; j < THE_SYSTEM.len; ++j) {
            if (i == j) continue;
            Body other = THE_SYSTEM.items[j];
            body_attract(self, other); 
        }
    }

    for (size_t i = 0; i < THE_SYSTEM.len; ++i) {
        body_update(&THE_SYSTEM.items[i]);    
    }
}

void body_print(Body b)
{
    printf("Body Pos { x = %f, y = %f, vx = %f, vy = %f, rad = %f, color = %x } \n", b.pos.x, b.pos.y, b.vel.x, b.vel.y, b.radius, *(int32_t *)&b.color);
}

void body_update(Body *b) 
{
    Vector2 new_vel = Vector2Add(b->vel, b->acc);
    Vector2 new_pos = Vector2Add(b->pos, new_vel);

    b->pos = new_pos;
    b->vel = new_vel;

    if (b->trail.len > TRAIL_POINTS) {
        vec_delete(&b->trail, 0);
    } 
    vec_append(&b->trail, new_pos);
}

void body_attract(Body* b, Body other)
{
    Vector2 dist = Vector2Subtract(other.pos, b->pos);
    float intensity = BIG_G * other.mass / Vector2LengthSqr(dist);
    Vector2 gravity_acc = Vector2Scale(Vector2Normalize(dist), intensity);
    b->acc = Vector2Add(b->acc, gravity_acc);
}

void body_draw(Body b)
{
    DrawSplineLinear(b.trail.items, b.trail.len, 50.0, RAYWHITE);
    DrawCircleV(b.pos, b.radius, b.color);
}

int main(void)
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Hello from raylib");
    SetWindowPosition(SCREEN_X, SCREEN_Y);
    SetTargetFPS(60);
    SetConfigFlags(FLAG_FULLSCREEN_MODE | FLAG_MSAA_4X_HINT);

    system_init();

    Camera2D cam = (Camera2D) {
        .offset = SCREEN_CENTER,
        .target = SCREEN_CENTER,
        .rotation = 0.0,
        .zoom     = 0.5,
    };


    while (!WindowShouldClose()) {
        if (IsKeyPressed(KEY_Q)) {
            break;
        }

        if (IsMouseButtonDown(MOUSE_BUTTON_MIDDLE)) {
            Vector2 delta_mouse = GetMouseDelta();
            cam.offset = Vector2Add(cam.offset, delta_mouse);
        }

        if (IsKeyPressed(KEY_R)) {
            cam.offset = SCREEN_CENTER;
        }

        float wheel = GetMouseWheelMove();
        if (wheel > 0) {
            cam.zoom *= 1.1;
        } else if (wheel < 0) {
            cam.zoom *= 0.9;
        }

        system_update();

        BeginDrawing();
        BeginMode2D(cam);

        ClearBackground(BLACK);
        for (size_t i = 0; i < THE_SYSTEM.len; ++i) {
            Body b;
            vec_at(&THE_SYSTEM, i, &b);
            body_draw(b);    
        }

        EndMode2D();
        EndDrawing();
    }
    CloseWindow();
}
