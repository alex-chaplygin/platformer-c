#include "engine/engine.h"
#include "generator.h"
#include "rooms.h"

/**
 * @brief Строит верх комнаты: очищает карту и делает потолок.
 * @param map Указатель на карту.
 */
void build_ceiling(int *map)
{
    int tiles[] = { TILE_WALL, TILE_HALF_WALL };
    map_fill_tiles(map, 0, 0, SCREEN_COLS, SCREEN_ROWS, TILE_EMPTY);
    map_fill_tiles(map, 0, 0, SCREEN_COLS, 4, TILE_WALL);
    map_fill_chessorder(map, 0, 4, SCREEN_COLS, 1, tiles, 2);
}

/**
 * @brief Строит комнату 4-1 со ступенчатой кладкой, дверями, веревкой и лестницей.
 * @param map Указатель на матрицу тайлов размером SCREEN_ROWS × SCREEN_COLS.
 */
map_t *room_4_1(int *map)
{
    build_ceiling(map);
    build_stairs(map, 19, 22, SCREEN_ROWS - 22);
    map_fill_tiles(map, 0, 5, 1, 17, TILE_WALL);
    map_fill_tiles(map, 9, 9, 1, 2, TILE_WALL);
    map_fill_tiles(map, 10, 9, 4, 3, TILE_WALL);
    map_fill_tiles(map, 14, 9, 8, 7, TILE_WALL);
    map_fill_tiles(map, 22, 9, 18, SCREEN_ROWS - 9, TILE_WALL);
    map_fill_tiles(map, 11, 12, 1, 1, TILE_WALL);
    map_fill_tiles(map, 12, 12, 2, 2, TILE_WALL);
    map_fill_tiles(map, 13, 14, 1, 1, TILE_WALL);
    map_fill_tiles(map, 15, 16, 1, 1, TILE_WALL);
    map_fill_tiles(map, 16, 16, 6, 2, TILE_WALL);
    map_fill_tiles(map, 0, 22, 19, SCREEN_ROWS - 22, TILE_WALL);
    map_fill_tiles(map, 21, 22, 1, SCREEN_ROWS - 22, TILE_WALL);
    map_fill_tiles(map, 9, 11, 1, 1, TILE_COL_LEFT);
    map_fill_tiles(map, 10, 12, 1, 1, TILE_COL_LEFT);
    map_fill_tiles(map, 11, 13, 1, 1, TILE_COL_LEFT);
    map_fill_tiles(map, 12, 14, 1, 1, TILE_COL_LEFT);
    map_fill_tiles(map, 21, 18, 1, 1, TILE_COL_LEFT);

    /// веревка
    build_rope(map, 3, 9, 11);
    map_t *m = create_map(map);
    /// двери в коридоре
    create_red_door(m, 12, 5);
    create_red_door(m, 22, 5);
    create_blue_door(m, 30, 5);
    create_blue_door(m, 34, 5);
    return m;
}

/**
 * @brief Строит коридор 4-2: комната 4-3 с лестницей и цепью.
 * @param map Указатель на матрицу тайлов размером SCREEN_ROWS × SCREEN_COLS.
 */
map_t *room_4_2(int *map)
{
    map_t *m2 = room_4_3(map);
    build_stairs(map, 19, 0, 9);
    map_fill_tiles(map, 0, 9, SCREEN_COLS, SCREEN_ROWS - 9, TILE_WALL);
    map_t *m = create_map(map);
    create_laser_gate(m, 30, 5);
    map_free(m2);
    return m;
}

/**
 * @brief Строит пустой коридор 4-3.
 * @param map Указатель на матрицу тайлов размером SCREEN_ROWS × SCREEN_COLS.
 */
map_t *room_4_3(int *map)
{
    build_ceiling(map);
    map_fill_tiles(map, 0, 9, SCREEN_COLS, SCREEN_ROWS - 9, TILE_WALL);
map_t *m = create_map(map); return m; }

/**
 * @brief Строит камеру 4-4 с лестницами, дорожками, колоннами и веревкой.
 * @param map Указатель на матрицу тайлов размером SCREEN_ROWS × SCREEN_COLS.
 */
map_t *room_4_4(int *map)
{
    build_ceiling(map);
    map_fill_tiles(map, 10, 4, 30, 1, TILE_WALL);

    map_fill_tiles(map, 13, 5, 1, 12, TILE_WALL);
    map_fill_tiles(map, 17, 5, 23, 2, TILE_WALL);
    map_fill_tiles(map, 17, 7, 1, 6, TILE_WALL);
    map_fill_tiles(map, 36, 7, 1, 1, TILE_WALL);
    map_fill_tiles(map, 37, 7, 2, 2, TILE_WALL);
    map_fill_tiles(map, 39, 7, 1, 17, TILE_WALL);
    map_fill_tiles(map, 0, 9, 2, 15, TILE_WALL);
    map_fill_tiles(map, 2, 9, 3, 3, TILE_WALL);
    map_fill_tiles(map, 5, 9, 2, 1, TILE_WALL);
    map_fill_tiles(map, 38, 9, 1, 1, TILE_WALL);
    map_fill_tiles(map, 5, 10, 1, 1, TILE_WALL);
    map_fill_tiles(map, 20, 11, 1, 8, TILE_WALL);
    map_fill_tiles(map, 21, 11, 3, 1, TILE_WALL);
    map_fill_tiles(map, 2, 12, 2, 1, TILE_WALL);
    map_fill_tiles(map, 2, 13, 1, 1, TILE_WALL);
    map_fill_tiles(map, 21, 15, 1, 1, TILE_WALL);
    map_fill_tiles(map, 34, 15, 1, 1, TILE_WALL);
    map_fill_tiles(map, 9, 16, 1, 1, TILE_WALL);
    map_fill_tiles(map, 12, 16, 1, 2, TILE_WALL);
    map_fill_tiles(map, 8, 17, 1, 1, TILE_WALL);
    map_fill_tiles(map, 11, 17, 1, 1, TILE_WALL);
    map_fill_tiles(map, 7, 18, 1, 1, TILE_WALL);
    map_fill_tiles(map, 10, 18, 1, 1, TILE_WALL);
    map_fill_tiles(map, 17, 18, 3, 1, TILE_WALL);
    map_fill_tiles(map, 2, 23, 7, 1, TILE_WALL);
    map_fill_tiles(map, 31, 23, 8, 1, TILE_WALL);
    map_fill_tiles(map, 0, 24, SCREEN_COLS, 1, TILE_WALL);
    map_fill_tiles(map, 7, 9, 2, 1, TILE_HALF_WALL);
    map_fill_tiles(map, 35, 15, 4, 1, TILE_HALF_WALL);
    map_fill_tiles(map, 10, 16, 2, 1, TILE_HALF_WALL);
    map_fill_tiles(map, 9, 17, 2, 1, TILE_HALF_WALL);
    map_fill_tiles(map, 8, 18, 2, 1, TILE_HALF_WALL);
    map_fill_tiles(map, 34, 19, 1, 1, TILE_HALF_WALL);
    map_fill_tiles(map, 37, 19, 2, 1, TILE_HALF_WALL);
    map_fill_tiles(map, 6, 10, 1, 1, TILE_COL_RIGHT);
    map_fill_tiles(map, 5, 11, 1, 1, TILE_COL_RIGHT);
    map_fill_tiles(map, 21, 16, 1, 1, TILE_COL_RIGHT);
    map_fill_tiles(map, 11, 18, 1, 1, TILE_COL_RIGHT);
    map_fill_tiles(map, 35, 7, 1, 1, TILE_COL_LEFT);
    map_fill_tiles(map, 36, 8, 1, 1, TILE_COL_LEFT);

    build_stairs(map, 18, 11, 7);
    build_stairs(map, 35, 19, 4);
    build_track(map, 26, 12, 5);
    build_track(map, 33, 14, 6);
    build_track(map, 22, 15, 7);
    build_track(map, 23, 17, 4);
    build_track(map, 25, 19, 4);
    build_track(map, 9, 23, 22);
    /// лестница в комнату сверху
    build_stairs(map, 19, 0, 4);
    /// колонны
    build_column(map, 11, 5, 11);
    build_column(map, 3, 13, 10);
    /// веревка
    build_rope(map, 15, 6, 11);
    map_t *m = create_map(map);
    return m;
}

/**
 * @brief Строит комнату 4-5 с центральной лестницей через потолок и пол.
 * @param map Указатель на матрицу тайлов размером SCREEN_ROWS × SCREEN_COLS.
 */
map_t *room_4_5(int *map)
{
    map_t *m2 = room_4_3(map);
    map_fill_tiles(map, 0, 4, 7, 1, TILE_WALL);
    map_fill_tiles(map, 32, 4, 8, 1, TILE_WALL);
    build_stairs(map, 19, 0, 9);
    build_stairs(map, 19, 9, SCREEN_ROWS - 9);
    map_fill_tiles(map, 0, 5, 4, 4, TILE_WALL);
    map_fill_tiles(map, 4, 5, 2, 1, TILE_WALL);
    map_fill_tiles(map, 33, 5, 2, 1, TILE_WALL);
    map_fill_tiles(map, 35, 5, 5, 4, TILE_WALL);
    map_fill_tiles(map, 4, 6, 1, 1, TILE_WALL);
    map_fill_tiles(map, 34, 6, 1, 1, TILE_WALL);
    map_fill_tiles(map, 0, 9, 19, SCREEN_ROWS - 9, TILE_WALL);
    map_fill_tiles(map, 21, 9, 19, SCREEN_ROWS - 9, TILE_WALL);
    map_t *m = create_map(map);
    map_free(m2);
    return m; 
}

/**
 * @brief Строит комнату 4-6: зеркальная комната 2-3 без косых уголков
 * и с лестницей через потолок.
 * @param map Указатель на матрицу тайлов размером SCREEN_ROWS × SCREEN_COLS.
 */
map_t *room_4_6(int *map)
{
    map_t *m2 = room_2_3(map);
    map_mirror(map);
    for (int i = 0; i < SCREEN_ROWS * SCREEN_COLS; i++)
        if (map[i] == TILE_COL_LEFT || map[i] == TILE_COL_RIGHT)
            map[i] = TILE_EMPTY;
    build_stairs(map, 19, 0, 9);
    map_t *m = create_map(map);
    map_free(m2);
    return m; 
}

/**
 * @brief Строит комнату 4-7, такую же как 3-5.
 * @param map Указатель на матрицу тайлов размером SCREEN_ROWS × SCREEN_COLS.
 */
map_t *room_4_7(int *map)
{
    return room_3_5(map);
}
