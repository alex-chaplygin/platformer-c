#include <stdio.h>
#include <stdlib.h>
#include "player.h"
#include "engine/backend.h"
#include "generator.h"

#ifndef TILE_SIZE
#define TILE_SIZE 32
#endif

#define CLIMB_WIDTH 20      /* ширина героя при лазании по лестнице */
#define WALK_FRAMES 4
#define CLIMB_FRAMES 2
#define WALK_DELAY 6        /* сколько кадров игры держится один кадр ходьбы */
#define CLIMB_DELAY 8

/* В карте лестница задана тайлами "верёвка" из generator.h. */
#define TILE_LADDER TILE_ROPE
#define TILE_LADDER_TOP TILE_ROPE_START

enum { STATE_IDLE, STATE_WALK, STATE_CLIMB };

struct player_t {
    sprite_t *sprite;               /* должен идти первым */
    image_t *idle[2];               /* [0] смотрит вправо, [1] влево */
    image_t *walk[2][WALK_FRAMES];  /* [направление][кадр] */
    image_t *climb[CLIMB_FRAMES];
    int width, height;
    int speed, jump_speed, fall_speed, climb_speed;
    int jump_timer;
    int climbing, facing_left;
    int state, frame, tick;         /* состояние картинки и её таймер */
};

/* Проверяет стены и полуплатформы. Выход за карту тоже считается препятствием. */
static int blocked(int **map, int cols, int rows,
                   int x, int y, int w, int h)
{
    int left = x / TILE_SIZE;
    int right = (x + w - 1) / TILE_SIZE;
    int top = y / TILE_SIZE;
    int bottom = (y + h - 1) / TILE_SIZE;

    for (int row = top; row <= bottom; row++) {
        for (int col = left; col <= right; col++) {
            if (row < 0 || row >= rows || col < 0 || col >= cols)
                return 1;

            if (map[row][col] == TILE_WALL ||
                map[row][col] == TILE_HALF_WALL)
                return 1;
        }
    }
    return 0;
}

/* При лазании проверяем только узкую середину персонажа. */
static int blocked_while_climbing(int **map, int cols, int rows,
                                  int x, int y, int w, int h)
{
    int width = CLIMB_WIDTH < w ? CLIMB_WIDTH : w;
    return blocked(map, cols, rows, x + (w - width) / 2, y, width, h);
}

/* Есть ли лестница в точке (px, py) в пикселях. */
static int is_ladder_at(int **map, int cols, int rows, int px, int py)
{
    int col = px / TILE_SIZE;
    int row = py / TILE_SIZE;

    if (row < 0 || row >= rows || col < 0 || col >= cols)
        return 0;
    return map[row][col] == TILE_LADDER || map[row][col] == TILE_LADDER_TOP;
}

/* Находит ближайшую лестницу и возвращает координату её центра.
 * Ряды ищем и чуть ниже ног, чтобы можно было схватиться за лестницу,
 * стоя на её верхнем краю, и спуститься по ней. */
static int find_ladder(int **map, int cols, int rows,
                       int x, int y, int w, int h, int *center_x)
{
    int left = x / TILE_SIZE;
    int right = (x + w - 1) / TILE_SIZE;
    int top = y / TILE_SIZE;
    int bottom = (y + h) / TILE_SIZE;
    int nearest = 1000000;
    int found = 0;

    for (int row = top; row <= bottom; row++) {
        for (int col = left; col <= right; col++) {
            if (!is_ladder_at(map, cols, rows,
                              col * TILE_SIZE, row * TILE_SIZE))
                continue;

            int ladder_x = col * TILE_SIZE + TILE_SIZE / 2;
            int distance = abs(ladder_x - (x + w / 2));

            if (distance < nearest) {
                nearest = distance;
                *center_x = ladder_x;
                found = 1;
            }
        }
    }
    return found;
}

/* Загружает кадр images/<name>_<n>.png. */
static image_t *load_frame(const char *name, int n)
{
    char path[64];
    snprintf(path, sizeof(path), "images/player/%s_%d.png", name, n);
    return load_image(path);
}

/* Выбирает картинку героя. moving = 1 - анимация идёт, 0 - кадр замер. */
static void show_picture(player_t *p, int state, int moving)
{
    int count = 1, delay = 1;

    if (state != p->state) {
        p->state = state;
        p->frame = 0;
        p->tick = 0;
    }
    if (state == STATE_WALK) {
        count = WALK_FRAMES;
        delay = WALK_DELAY;
    } else if (state == STATE_CLIMB) {
        count = CLIMB_FRAMES;
        delay = CLIMB_DELAY;
    }

    if (moving && ++p->tick >= delay) {
        p->tick = 0;
        p->frame = (p->frame + 1) % count;
    }

    if (state == STATE_WALK)
        p->sprite->im = p->walk[p->facing_left][p->frame];
    else if (state == STATE_CLIMB)
        p->sprite->im = p->climb[p->frame];
    else
        p->sprite->im = p->idle[p->facing_left];
}

player_t *player_create(int x, int y, int z)
{
    player_t *p = calloc(1, sizeof(*p));
    if (!p)
        return NULL;

    p->idle[0] = load_image("images/player/Sprite_right.png");
    p->idle[1] = load_image("images/player/Sprite_left.png");
    for (int i = 0; i < WALK_FRAMES; i++) {
        p->walk[0][i] = load_frame("hero_walk_right", i);
        p->walk[1][i] = load_frame("hero_walk_left", i);
    }
    for (int i = 0; i < CLIMB_FRAMES; i++)
        p->climb[i] = load_frame("hero_climb", i);

    int ok = p->idle[0] && p->idle[1];
    for (int i = 0; i < WALK_FRAMES; i++)
        ok = ok && p->walk[0][i] && p->walk[1][i];
    for (int i = 0; i < CLIMB_FRAMES; i++)
        ok = ok && p->climb[i];
    if (!ok) {
        free(p);
        return NULL;
    }

    p->width = image_width(p->idle[0]);
    p->height = image_height(p->idle[0]);
    p->speed = 5;
    p->jump_speed = 7;
    p->fall_speed = 7;
    p->climb_speed = 3;
    p->state = STATE_IDLE;

    p->sprite = add_sprite(p->idle[0], x, y, z);
    if (!p->sprite) {
        free(p);
        return NULL;
    }
    return p;
}

void player_update(player_t *p, int **map, int cols, int rows)
{
    if (!p || !p->sprite || !map)
        return;

    int x = p->sprite->x;
    int y = p->sprite->y;
    int moved_x = 0;
    int moved_y = 0;
    int on_ground = blocked(map, cols, rows, x, y + 1,
                            p->width, p->height);

    /* Движение влево и вправо. */
    if (key_pressed("A")) {
        p->facing_left = 1;
        if (!blocked(map, cols, rows, x - p->speed, y,
                     p->width, p->height)) {
            x -= p->speed;
            moved_x = 1;
        }
    }
    if (key_pressed("D")) {
        p->facing_left = 0;
        if (!blocked(map, cols, rows, x + p->speed, y,
                     p->width, p->height)) {
            x += p->speed;
            moved_x = 1;
        }
    }

    /* Проверяем, находится ли персонаж рядом с лестницей. */
    int ladder_x;
    int ladder = find_ladder(map, cols, rows, x, y,
                             p->width, p->height, &ladder_x);

    /* Схватиться за лестницу: W или S, если там хватает места. */
    if (!p->climbing && ladder &&
        (key_pressed("W") || key_pressed("S"))) {
        int grab_x = ladder_x - p->width / 2;
        if (!blocked_while_climbing(map, cols, rows, grab_x, y,
                                    p->width, p->height)) {
            p->climbing = 1;
            p->jump_timer = 0;
            x = grab_x;
        }
    }

    /* Отпустить лестницу: ушли в сторону или лестница кончилась. */
    if (p->climbing && (moved_x || !ladder))
        p->climbing = 0;

    if (p->climbing) {
        if (key_pressed("W")) {
            int center = x + p->width / 2;
            if (is_ladder_at(map, cols, rows, center,
                             y - p->climb_speed + p->height)) {
                if (!blocked_while_climbing(map, cols, rows, x,
                                            y - p->climb_speed,
                                            p->width, p->height)) {
                    y -= p->climb_speed;
                    moved_y = 1;
                }
            } else {
                /* Лестница кончилась: встаём точно на её верхний край. */
                while (is_ladder_at(map, cols, rows, center,
                                    y - 1 + p->height))
                    y--;
            }
        }
        if (key_pressed("S") &&
            !blocked_while_climbing(map, cols, rows, x, y + p->climb_speed,
                                    p->width, p->height)) {
            y += p->climb_speed;
            moved_y = 1;
        }
    } else {
        /* Прыжок и падение. */
        if (key_pressed("W") && on_ground)
            p->jump_timer = 15;

        if (p->jump_timer > 0) {
            if (!blocked(map, cols, rows, x, y - p->jump_speed,
                         p->width, p->height)) {
                y -= p->jump_speed;
                p->jump_timer--;
            } else {
                p->jump_timer = 0;
            }
        } else if (!blocked(map, cols, rows, x, y + p->fall_speed,
                            p->width, p->height)) {
            y += p->fall_speed;
        } else {
            while (!blocked(map, cols, rows, x, y + 1,
                            p->width, p->height))
                y++;
        }
    }

    /* Выбираем картинку героя. */
    if (p->climbing)
        show_picture(p, STATE_CLIMB, moved_y);
    else if (moved_x && blocked(map, cols, rows, x, y + 1,
                                p->width, p->height))
        show_picture(p, STATE_WALK, 1);
    else
        show_picture(p, STATE_IDLE, 0);

    move_sprite(p->sprite, x, y);
}

void player_destroy(player_t *p)
{
    if (!p)
        return;

    remove_sprite(p->sprite);
    free(p);
}
