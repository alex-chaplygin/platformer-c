/**
 * @file   plat.c
 * @author alex <alex@alex-home>
 * @date   Fri Dec 11 08:26:39 2026
 * 
 * @brief  Модуль создания движущейся дорожки и исчезающей платформы
 * 
 */
#include <stdlib.h>
#include "engine/engine.h"
#include "generator.h"
#include "mont.h"

/** 
 * Создать движущуюся дорожку
 *
 * @param length длина дорожки
 * @param x координата x в тайлах
 * @param y координата y в тайлах
 * @param dir 1 — по часовой, -1 — против часовой
 */
void create_track(int length, int tx, int ty, int dir)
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
    add_animation(create_tile_animation(track_tiles, length, 1, 4, 10, 1), tx, ty, 0);
}


/** 
 * Создать исчезающую платформу
 *
 * @param length длина платформы
 * @param x координата x в тайлах
 * @param y координата y в тайлах
 */
void create_platform(int length, int tx, int ty)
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
    add_animation(create_tile_animation(plat_tiles, length, 1, 7, 10, 1), tx, ty, 0);
}
/**
 * Создать лазерные ворота
 *
 * @param length высота ворот
 * @param tx координата x в тайлах
 * @param ty координата y в тайлах
 */
void create_laser_gate(int length, int tx, int ty)
{
    int* laser_tiles = malloc(2 * length * sizeof(int));
    for (int i = 0; i < length; i++) {
        laser_tiles[0 * length + i] = TILE_LASER_1;
        laser_tiles[1 * length + i] = TILE_LASER_2;
    }
    add_animation(create_tile_animation(laser_tiles, 1, length, 2, 8, 1), tx, ty, 0);
}