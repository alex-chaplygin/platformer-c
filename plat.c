/**
 * @file   plat.c
 * @author alex <alex@alex-home>
 * @date   Fri Dec 11 08:26:39 2026
 * 
 * @brief  Модуль создания движущейся дорожки и исчезающей платформы
 * 
 */
#include <stdio.h>
#include <stdlib.h>
#include "engine/engine.h"
#include "generator.h"
#include "mont.h"

/** 
 * Заполнить тайлы карты из анимации объекта
 *
 * @param obj 
 */
void fill_plat_tiles(object_t *obj)
{
    map_t *m = obj->map;
    animation_t *a = obj->sprite->anim;
    int *t = a->tiles + a->current_frame * a->width * a->height;
    for (int y = 0; y < a->height; y++)
	for (int x = 0; x < a->width; x++)
	    set_map_tile(m, obj->pos.y / TILE_SIZE + y, obj->pos.x / TILE_SIZE + x, *t++);
}

/** 
 * создать конвейер
 *
 * @param m карта
 * @param tx координаты в тайлах левого тайла
 * @param ty 
 * @param length длина конвеера
 * @param dir направление движениея, 1 - вправо, -1 - влево
 */
void create_track(map_t *m, int tx, int ty, int length, int dir)
{
    int start[] = { TILE_TRACK_START, TILE_TRACK_START_2, TILE_TRACK_START_3, TILE_TRACK_START_4 };
    int mid[] = { TILE_TRACK,       TILE_TRACK_2,       TILE_TRACK_3,       TILE_TRACK_4 };
    int end[] = { TILE_TRACK_END,   TILE_TRACK_END_2,   TILE_TRACK_END_3,   TILE_TRACK_END_4 };
    int* track_tiles = malloc(4 * length * sizeof(int));

    for (int i = 0; i < length; i++) {
        int* src = (i == 0) ? start : (i == length - 1) ? end : mid;
        for (int f = 0; f < 4; f++) {
            int idx = (dir > 0) ? f : (3 - f);
            track_tiles[f * length + i] = src[idx];
        }
    }
    animation_t *a = create_tile_animation(track_tiles, length, 1, 4, 10, 1);
    vec3_t v = vec3_create(tx * TILE_SIZE, ty * TILE_SIZE, 10);
    object_t *o = create_object(TRACK_ID, v, TRACK);
    o->sprite = add_animation(a, v.x, v.y, v.z);
    map_add_object(m, o);
    fill_plat_tiles(o);
}

/** 
 * создать исчезающую платформу
 *
 * @param m карта
 * @param tx координаты в тайлах левого тайла
 * @param ty 
 * @param length длина платфорсы
 */
void create_platform(map_t *m, int tx, int ty, int length)
{
    int *plat_tiles = malloc(7 * length * sizeof(int));
    for (int i = 0; i < length; i++) {
        plat_tiles[0 * length + i] = TILE_PLATFORM;
        plat_tiles[1 * length + i] = TILE_PLATFORM_2;
        plat_tiles[2 * length + i] = TILE_PLATFORM_3;
        plat_tiles[3 * length + i] = TILE_PLATFORM_2;
        plat_tiles[4 * length + i] = TILE_PLATFORM_3;
        plat_tiles[5 * length + i] = TILE_EMPTY;
        plat_tiles[6 * length + i] = TILE_EMPTY;
    }
    animation_t *a = create_tile_animation(plat_tiles, length, 1, 7, 10, 1);
    vec3_t v = vec3_create(tx * TILE_SIZE, ty * TILE_SIZE, 1);
    object_t *o = create_object(PLATFORM_ID, v, PLATFORM);
    o->sprite = add_animation(a, v.x, v.y, v.z);
    map_add_object(m, o);
}

/** 
 * создать лазерные ворота
 *
 * @param m карта
 * @param tx координаты в тайлах верхнего тайла
 * @param ty 
 */
void create_laser_gate(map_t *m, int tx, int ty)
{
    int* laser_tiles = malloc(2 * LASER_GATE_HEIGHT * sizeof(int));
    for (int i = 0; i < LASER_GATE_HEIGHT; i++) {
        laser_tiles[0 * LASER_GATE_HEIGHT + i] = TILE_LASER_1;
        laser_tiles[1 * LASER_GATE_HEIGHT + i] = TILE_LASER_2;
    }
    animation_t *a = create_tile_animation(laser_tiles, 1, LASER_GATE_HEIGHT, 2, 8, 1);
    vec3_t v = vec3_create(tx * TILE_SIZE, ty * TILE_SIZE, 1);
    object_t *o = create_object(LASER_GATE_ID, v, LASER_GATE);
    o->sprite = add_animation(a, v.x, v.y, v.z);
    map_add_object(m, o);
}

/** 
 * Создать анимацию для двери
 *
 * @param tile тайл двери
 *
 * @return анимацию
 */
animation_t *door_animation(int tile)
{
    int *tiles = malloc(DOOR_HEIGHT * sizeof(int));
    int *t = tiles;
    for (int i = 0; i < DOOR_HEIGHT; i++)
	*t++ = tile;
    return create_tile_animation(tiles, 1, DOOR_HEIGHT, 1, 1, 0);
}

// создать двери, tx, ty - координаты в тайлах верхнего тайла (сделать общий макрос)
#define CREATE_DOOR(m, tx, ty, id, state, tile)			\
    vec3_t v = vec3_create(tx * TILE_SIZE, ty * TILE_SIZE, 1);\
    object_t *o = create_object(id, v, state);\
    o->sprite = add_animation(door_animation(tile), v.x, v.y, v.z);\
    map_add_object(m, o);

void create_blue_door(map_t *m, int tx, int ty)
{
    CREATE_DOOR(m, tx, ty, BLUE_DOOR_ID, BLUE_DOOR, TILE_BLUE_DOOR);
}

void create_red_door(map_t *m, int tx, int ty)
{
    CREATE_DOOR(m, tx, ty, RED_DOOR_ID, RED_DOOR, TILE_RED_DOOR);
}

void create_cyan_door(map_t *m, int tx, int ty)
{
    CREATE_DOOR(m, tx, ty, CYAN_DOOR_ID, CYAN_DOOR, TILE_DOOR);
}

/** 
 * Инициализация состояний платформ
 */
void init_plats()
{
    register_state(TRACK, NULL, NULL, fill_plat_tiles, NULL);
    register_state(PLATFORM, NULL, NULL, NULL, fill_plat_tiles);
    register_state(LASER_GATE, NULL, NULL, NULL, fill_plat_tiles);
    register_state(RED_DOOR, NULL, NULL, NULL, fill_plat_tiles);
    register_state(BLUE_DOOR, NULL, NULL, NULL, fill_plat_tiles);
    register_state(CYAN_DOOR, NULL, NULL, NULL, fill_plat_tiles);
    register_state(OPEN_DOOR, NULL, NULL, fill_plat_tiles, NULL);
}
