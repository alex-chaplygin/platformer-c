#include "generator.h"
#include "rooms.h"

/**
 * @brief Заполняет участок строки повтором из четырёх тайлов пламени.
 * Участок должен целиком помещаться в матрице.
 * @param map Указатель на матрицу тайлов.
 * @param x Начальный столбец участка.
 * @param y Строка участка.
 * @param width Ширина участка в тайлах.
 * @param phase Неотрицательный сдвиг узора от начала участка.
 */
static void fill_flames(int *map, int x, int y, int width, int phase)
{
    const int tiles[] = { TILE_FIRE_1, TILE_FIRE_2, TILE_FIRE_3, TILE_FIRE_4 };
    for (int col = 0; col < width; col++)
	map_set_tile(map, y, x + col, tiles[(col + phase) % 4]);
}

/**
 * @brief Заполняет участок строки повтором из пяти тайлов лавы и кладки.
 * Участок должен целиком помещаться в матрице.
 * @param map Указатель на матрицу тайлов.
 * @param x Начальный столбец участка.
 * @param y Строка участка.
 * @param width Ширина участка в тайлах.
 * @param phase Неотрицательный сдвиг узора относительно столбца карты.
 */
static void fill_lava(int *map, int x, int y, int width, int phase)
{
    const int tiles[] = {
        TILE_LAVA_BRICK_1, TILE_LAVA_BRICK_2, TILE_LAVA_BRICK_1, TILE_LAVA, TILE_LAVA_BRICK_3,
    };
    for (int col = x; col < x + width; col++)
	map_set_tile(map, y, col, tiles[(col + phase) % 5]);
}

/**
 * @brief Размещает полосу шипов второго вида шириной семь тайлов.
 * Участок должен целиком помещаться в матрице.
 * @param map Указатель на матрицу тайлов.
 * @param x Начальный столбец участка.
 * @param y Строка участка.
 */
static void build_short_track(int *map, int x, int y)
{
    map_set_tile(map, y, x, TILE_TRACK_START_2);
    map_fill_tiles(map, x + 1, y, 5, 1, TILE_TRACK_2);
    map_set_tile(map, y, x, TILE_TRACK_END_2);
}

/**
 * @brief Создает комнату 7.1 шестого уровня игры
 * @param map Указатель на карту
 */
void room_7_1(int *map)
{
	room_6_1(map);
}

/**
 * @brief Создает комнату 7.2 шестого уровня игры
 * @param map Указатель на карту
 */
void room_7_2(int *map)
{
	map_fill_tiles(map, 0, 0, SCREEN_COLS, SCREEN_ROWS, TILE_EMPTY);

	map_fill_tiles(map, 0, 0, 19, 4, TILE_WALL);
	map_fill_tiles(map, 21, 0, 19, 4, TILE_WALL);
	map_fill_tiles(map, 0, 4, 19, 1, TILE_WALL);
	map_fill_tiles(map, 21, 4, 19, 1, TILE_WALL);

	map_fill_tiles(map, 0, 5, 1, 19, TILE_WALL);
	map_fill_tiles(map, 39, 5, 1, 19, TILE_WALL);

	map_fill_tiles(map, 1, 5, 5, 4, TILE_WALL);
	map_fill_tiles(map, 34, 5, 5, 4, TILE_WALL);

	map_fill_tiles(map, 1, 9, 6, 1, TILE_WALL);
	map_fill_tiles(map, 9, 9, 21, 1, TILE_WALL);
	map_fill_tiles(map, 32, 9, 7, 1, TILE_WALL);

	map_fill_tiles(map, 1, 14, 17, 1, TILE_WALL);
	map_fill_tiles(map, 20, 14, 19, 1, TILE_WALL);

	map_fill_tiles(map, 1, 19, 6, 1, TILE_WALL);
	map_fill_tiles(map, 9, 19, 22, 1, TILE_WALL);
	map_fill_tiles(map, 33, 19, 6, 1, TILE_WALL);

	map_fill_tiles(map, 0, 24, 19, 1, TILE_WALL);
	map_fill_tiles(map, 21, 24, 19, 1, TILE_WALL);
	map_fill_tiles(map, 18, 23, 1, 1, TILE_WALL);
	map_fill_tiles(map, 21, 23, 1, 1, TILE_WALL);

	build_stairs(map, 19, 0, 9);
	build_stairs(map, 7, 9, 5);
	build_stairs(map, 30, 9, 5);
	build_stairs(map, 18, 14, 5);
	build_stairs(map, 7, 19, 5);
	build_stairs(map, 31, 19, 5);
	build_stairs(map, 19, 23, 2);
}

/**
 * @brief Создает комнату 7.3 шестого уровня игры
 * @param map Указатель на карту
 */
void room_7_3(int *map)
{
	map_fill_tiles(map, 0, 0, SCREEN_COLS, SCREEN_ROWS, TILE_EMPTY);

	map_fill_tiles(map, 0, 0, 19, 4, TILE_WALL);
	map_fill_tiles(map, 21, 0, 19, 4, TILE_WALL);
        map_fill_tiles(map, 0, 4, 19, 1, TILE_WALL);
	map_fill_tiles(map, 21, 4, 19, 1, TILE_WALL);

	map_fill_tiles(map, 0, 5, 1, 19, TILE_WALL);
	map_fill_tiles(map, 39, 5, 1, 19, TILE_WALL);

	map_fill_tiles(map, 1, 9, 6, 1, TILE_WALL);
	map_fill_tiles(map, 9, 9, 21, 1, TILE_WALL);
	map_fill_tiles(map, 32, 9, 7, 1, TILE_WALL);

	map_fill_tiles(map, 1, 14, 12, 1, TILE_WALL);
	map_fill_tiles(map, 25, 14, 14, 1, TILE_WALL);

	map_fill_tiles(map, 1, 19, 18, 1, TILE_WALL);
	map_fill_tiles(map, 21, 19, 18, 1, TILE_WALL);

	map_fill_tiles(map, 0, 22, 19, 3, TILE_WALL);
	map_fill_tiles(map, 21, 22, 19, 3, TILE_WALL);

	map_fill_tiles(map, 1, 20, 18, 1, TILE_EMPTY);
	map_fill_tiles(map, 21, 20, 18, 1, TILE_EMPTY);
	fill_flames(map, 1, 21, 18, 0);
	fill_flames(map, 21, 21, 18, 0);
	fill_lava(map, 2, 22, 15, 4);
	fill_lava(map, 23, 22, 15, 4);

	map_fill_tiles(map, 18, 19, 1, 3, TILE_WALL);
        map_fill_tiles(map, 21, 19, 1, 3, TILE_WALL);
        map_fill_tiles(map, 17, 21, 1, 1, TILE_WALL);
        map_fill_tiles(map, 22, 21, 1, 1, TILE_WALL);
	map_fill_tiles(map, 1, 21, 1, 1, TILE_WALL);
        map_fill_tiles(map, 38, 21, 1, 1, TILE_WALL);

	build_stairs(map, 19, 0, 9);
	build_stairs(map, 7, 9, 5);
	build_stairs(map, 30, 9, 5);
	build_rope(map, 17, 11, 7);
	build_stairs(map, 19, 19, 6);
}

/**
 * @brief Создает комнату 7.4 шестого уровня игры
 * @param map Указатель на карту
 */
void room_7_4(int *map)
{
	room_7_3(map);

	map_fill_tiles(map, 39, 5, 1, 4, TILE_EMPTY);
}

/**
 * @brief Создает комнату 7.5 шестого уровня игры
 * @param map Указатель на карту
 */
void room_7_5(int *map)
{
	room_5_4(map);
}

/**
 * @brief Создает комнату 7.6 шестого уровня игры
 * @param map Указатель на карту
 */
void room_7_6(int *map)
{
	room_4_3(map);
}

/**
 * @brief Создает комнату 7.7 шестого уровня игры
 * @param map Указатель на карту
 */
void room_7_7(int *map)
{
    map_fill_tiles(map, 0, 0, SCREEN_COLS, SCREEN_ROWS, TILE_EMPTY);

    map_fill_tiles(map, 0, 0, SCREEN_COLS, 4, TILE_WALL);
    map_fill_tiles(map, 0, 4, 31, 1, TILE_HALF_WALL);

    for (int i = 0; i < 9; i++)
        map_fill_tiles(map, 31 + i, 4 + i, 9 - i, 1, TILE_WALL);

    map_fill_tiles(map, 39, 13, 1, 12, TILE_WALL);

    for (int i = 0; i < 5; i++)
        map_fill_tiles(map, 0, 9 + i, 5 - i, 1, TILE_WALL);

    map_fill_tiles(map, 0, 14, 1, 11, TILE_WALL);

    map_fill_tiles(map, 12, 9, 8, 1, TILE_HALF_WALL);
    map_fill_tiles(map, 20, 9, 5, 1, TILE_WALL);
    map_fill_tiles(map, 11, 14, 9, 1, TILE_HALF_WALL);

    map_fill_tiles(map, 21, 10, 1, 5, TILE_WALL);
    map_fill_tiles(map, 20, 14, 1, 1, TILE_WALL);
    map_fill_tiles(map, 24, 10, 2, 1, TILE_WALL);
    map_fill_tiles(map, 25, 11, 2, 1, TILE_WALL);
    map_fill_tiles(map, 26, 12, 2, 1, TILE_WALL);
    map_fill_tiles(map, 27, 13, 3, 1, TILE_WALL);
    map_fill_tiles(map, 21, 15, 2, 1, TILE_WALL);
    map_fill_tiles(map, 21, 16, 3, 1, TILE_WALL);
    map_fill_tiles(map, 21, 17, 12, 1, TILE_WALL);
    map_fill_tiles(map, 34, 14, 1, 1, TILE_WALL);
    map_fill_tiles(map, 33, 15, 2, 1, TILE_WALL);
    map_fill_tiles(map, 32, 16, 2, 1, TILE_WALL);
    map_fill_tiles(map, 37, 14, 3, 2, TILE_WALL);

    fill_flames(map, 22, 11, 2, 0);
    fill_lava(map, 22, 12, 2, 4);
    fill_flames(map, 24, 12, 1, 0);
    fill_lava(map, 22, 13, 3, 4);
    fill_flames(map, 25, 13, 1, 0);
    fill_lava(map, 22, 14, 4, 4);
    fill_flames(map, 26, 14, 8, 0);
    fill_lava(map, 23, 15, 10, 4);
    fill_lava(map, 24, 16, 8, 4);

    map_fill_tiles(map, 0, 20, 5, 3, TILE_WALL);
    map_fill_tiles(map, 7, 19, 1, 4, TILE_WALL);
    map_fill_tiles(map, 10, 18, 1, 5, TILE_WALL);
    map_fill_tiles(map, 13, 19, 1, 4, TILE_WALL);
    map_fill_tiles(map, 0, 23, SCREEN_COLS, 2, TILE_WALL);
    map_fill_tiles(map, 16, 22, 24, 1, TILE_WALL);

    fill_flames(map, 5, 21, 2, 0);
    fill_lava(map, 5, 22, 2, 4);

    fill_flames(map, 8, 22, 2, 0);
    fill_lava(map, 8, 23, 2, 4);

    fill_flames(map, 11, 22, 2, 0);
    fill_lava(map, 11, 23, 2, 4);

    fill_flames(map, 14, 21, 2, 0);
    fill_lava(map, 14, 22, 2, 4);

    build_stairs(map, 19, 0, 9);
    build_stairs(map, 15, 9, 5);
    build_stairs(map, 35, 14, 6);
    build_stairs(map, 19, 22, 3);

    build_rope(map, 7, 13, 3);
    build_rope(map, 4, 15, 3);

    build_track(map, 5, 9, 7);
    build_track(map, 16, 20, 3);

    build_platform(map, 8, 21, 2);
    build_platform(map, 11, 21, 2);
}
/**
 * @brief Создает комнату 7.8 шестого уровня игры
 * @param map Указатель на карту
 */
void room_7_8(int *map)
{
	room_4_2(map);

	map_fill_tiles(map, 0, 5, 1, 4, TILE_WALL);
}

/**
 * @brief Создает комнату 7.9 шестого уровня игры
 * @param map Указатель на карту
 */
void room_7_9(int *map)
{
	int tiles[] = { TILE_HALF_WALL, TILE_WALL };
	map_fill_tiles(map, 0, 0, SCREEN_COLS, SCREEN_ROWS, TILE_EMPTY);

	map_fill_tiles(map, 0, 0, SCREEN_COLS, 4, TILE_WALL);
	map_fill_chessorder(map, 0, 4, SCREEN_COLS, 1, tiles, 2);

	map_fill_tiles(map, 39, 5, 1, 4, TILE_WALL);

	map_fill_tiles(map, 0, 9, SCREEN_COLS, SCREEN_ROWS - 9, TILE_WALL);

	build_stairs(map, 19, 0, 9);
}

/**
 * @brief Создает комнату 7.10 шестого уровня игры
 * @param map Указатель на карту
 */
void room_7_10(int *map)
{
	map_fill_tiles(map, 0, 0, SCREEN_COLS, SCREEN_ROWS, TILE_EMPTY);

	map_fill_tiles(map, 0, 0, 19, 3, TILE_WALL);
	map_fill_tiles(map, 21, 0, 19, 3, TILE_WALL);

	map_fill_tiles(map, 0, 3, 18, 1, TILE_WALL);
	map_fill_tiles(map, 22, 3, 18, 1, TILE_WALL);
	map_fill_tiles(map, 0, 4, 18, 1, TILE_WALL);
	map_fill_tiles(map, 22, 4, 18, 1, TILE_WALL);
	map_fill_tiles(map, 18, 3, 1, 2, TILE_WALL);
	map_fill_tiles(map, 21, 3, 1, 2, TILE_WALL);

	map_fill_tiles(map, 0, 5, 16, 1, TILE_WALL);
	map_fill_tiles(map, 24, 5, 16, 1, TILE_WALL);
	map_fill_tiles(map, 0, 6, 2, 17, TILE_WALL);
	map_fill_tiles(map, 24, 6, 16, 2, TILE_WALL);
	map_fill_tiles(map, 23, 8, 17, 1, TILE_WALL);

	map_fill_tiles(map, 23, 9, 17, 8, TILE_WALL);
        map_fill_tiles(map, 22, 9, 1, 1, TILE_WALL);
        map_fill_tiles(map, 22, 14, 1, 1, TILE_WALL);
	map_fill_tiles(map, 21, 15, 19, 4, TILE_WALL);
	map_fill_tiles(map, 21, 19, 19, 6, TILE_WALL);

	map_fill_tiles(map, 2, 9, 8, 1, TILE_WALL);
	map_fill_tiles(map, 17, 9, 5, 1, TILE_WALL);
	map_fill_tiles(map, 13, 14, 9, 1, TILE_WALL);
	map_fill_tiles(map, 13, 19, 6, 1, TILE_WALL);
        map_fill_tiles(map, 17, 19, 2, 4, TILE_WALL);

	map_fill_tiles(map, 0, 23, 19, 2, TILE_WALL);
	fill_flames(map, 2, 21, 15, 0);
	fill_lava(map, 2, 22, 15, 4);

	build_stairs(map, 19, 0, 9);
	build_rope(map, 4, 10, 8);
	build_rope(map, 9, 10, 10);
	build_stairs(map, 19, 19, 6);
}
/**
 * @brief Создает комнату 7.11 шестого уровня игры
 * @param map Указатель на карту
 */
void room_7_11(int *map)
{
	room_7_12(map);

	map_fill_tiles(map, 0, 4, 11, 5, TILE_WALL);
	map_fill_tiles(map, 2, 18, 4, 1, TILE_EMPTY);
	map_fill_tiles(map, 33, 18, 5, 1, TILE_EMPTY);
}

/**
 * @brief Создает комнату 7.12 шестого уровня игры
 * @param map Указатель на карту
 */
void room_7_12(int *map)
{
	int tiles[] = { TILE_WALL, TILE_HALF_WALL };
	map_fill_tiles(map, 0, 0, SCREEN_COLS, SCREEN_ROWS, TILE_EMPTY);

	map_fill_tiles(map, 0, 0, SCREEN_COLS, 4, TILE_WALL);
	map_fill_chessorder(map, 0, 4, SCREEN_COLS, 1, tiles, 2);

	map_fill_tiles(map, 0, 9, 3, 1, TILE_WALL);
	map_fill_tiles(map, 3, 9, 32, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 35, 9, 5, 1, TILE_WALL);

	map_fill_tiles(map, 0, 10, 3, 1, TILE_WALL);
	map_fill_tiles(map, 0, 11, 2, 1, TILE_WALL);
	map_fill_tiles(map, 0, 12, 1, 12, TILE_WALL);
	map_fill_tiles(map, 36, 10, 4, 1, TILE_WALL);
	map_fill_tiles(map, 37, 11, 3, 1, TILE_WALL);
	map_fill_tiles(map, 38, 12, 2, 1, TILE_WALL);
	map_fill_tiles(map, 39, 13, 1, 11, TILE_WALL);

	map_fill_tiles(map, 12, 15, 3, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 25, 15, 3, 1, TILE_HALF_WALL);

	map_fill_tiles(map, 7, 18, 25, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 15, 18, 1, 1, TILE_WALL);
	map_fill_tiles(map, 24, 18, 1, 1, TILE_WALL);

	map_fill_tiles(map, 0, 20, 3, 1, TILE_WALL);
	map_fill_tiles(map, 0, 21, 5, 2, TILE_WALL);
	map_fill_tiles(map, 37, 20, 3, 1, TILE_WALL);
	map_fill_tiles(map, 35, 21, 5, 2, TILE_WALL);
	map_fill_tiles(map, 0, 23, SCREEN_COLS, 2, TILE_WALL);

	build_stairs(map, 19, 0, 9);
	build_stairs(map, 12, 9, 6);
	build_stairs(map, 26, 9, 6);
	build_stairs(map, 19, 15, 3);
	build_stairs(map, 19, 23, 2);

	build_track(map, 15, 15, 4);
	build_track(map, 21, 15, 4);

	build_platform(map, 2, 18, 4);
	build_platform(map, 33, 18, 5);

	build_door(map, 14, 5, 4);
	build_door(map, 24, 5, 4);
	build_door(map, 15, 19, 4);
	build_door(map, 24, 19, 4);
}
/**
 * @brief Создает комнату 7.13 шестого уровня игры
 * @param map Указатель на карту
 */
void room_7_13(int *map)
{
	int tiles[] = { TILE_WALL, TILE_HALF_WALL };
	map_fill_tiles(map, 0, 0, SCREEN_COLS, SCREEN_ROWS, TILE_EMPTY);

	map_fill_tiles(map, 0, 0, SCREEN_COLS, 4, TILE_WALL);
	map_fill_chessorder(map, 0, 4, 24, 1, tiles, 2);
	map_fill_tiles(map, 23, 4, 17, 1, TILE_WALL);

	map_fill_tiles(map, 24, 5, 16, 4, TILE_WALL);

	map_fill_tiles(map, 0, 9, SCREEN_COLS, SCREEN_ROWS - 9, TILE_WALL);
}
