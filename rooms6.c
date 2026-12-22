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

static int ceiling[] = { TILE_WALL, TILE_HALF_WALL };




/**
 * @brief Создает комнату 6.1 шестого уровня игры
 * @param map Указатель на карту
 */
void room_6_1(int *map)
{
	int tiles[] = { TILE_WALL, TILE_HALF_WALL };
	map_fill_tiles(map, 0, 0, SCREEN_COLS, SCREEN_ROWS, TILE_WALL);
	map_fill_tiles(map, 16, 5, 8, 4, TILE_EMPTY);
	map_fill_chessorder(map, 16, 4, 8, 1, tiles, 2);
	build_stairs(map, 19, 9, SCREEN_ROWS - 9);
}

/**
 * @brief Создает комнату 6.2 шестого уровня игры
 * @param map Указатель на карту
 */
void room_6_2(int *map)
{
	room_4_2(map);

	map_fill_tiles(map, 14, 5, 1, 4, TILE_WALL);
	map_fill_tiles(map, 26, 5, 1, 4, TILE_WALL);

	build_stairs(map, 19, 9, SCREEN_ROWS - 9);
}

/**
 * @brief Создает комнату 6.3 шестого уровня игры
 * @param map Указатель на карту
 */
void room_6_3(int *map)
{
	int tiles[] = { TILE_WALL, TILE_HALF_WALL };
	map_fill_tiles(map, 0, 0, SCREEN_COLS, SCREEN_ROWS, TILE_EMPTY);
	map_fill_tiles(map, 0, 0, SCREEN_COLS, 4, TILE_WALL);
	map_fill_chessorder(map, 0, 4, SCREEN_COLS, 1, tiles, 2);
	map_fill_tiles(map, 0, 4, 1, 21, TILE_WALL);
	map_fill_tiles(map, 39, 9, 1, 16, TILE_WALL);

	map_fill_tiles(map, 0, 19, SCREEN_COLS, SCREEN_ROWS - 19, TILE_WALL);

	// Строка 1 (y = 19)
	map_fill_tiles(map, 3, 19, 14, 1, TILE_EMPTY);

	map_fill_tiles(map, 23, 19, 1, 1, TILE_FIRE_2);
	map_fill_tiles(map, 24, 19, 1, 1, TILE_FIRE_1);
	map_fill_tiles(map, 25, 19, 1, 1, TILE_FIRE_2);
	map_fill_tiles(map, 26, 19, 1, 1, TILE_FIRE_1);
	map_fill_tiles(map, 29, 19, 1, 1, TILE_FIRE_2);
	map_fill_tiles(map, 32, 19, 1, 1, TILE_FIRE_1);
	map_fill_tiles(map, 33, 19, 1, 1, TILE_FIRE_2);
	map_fill_tiles(map, 36, 19, 1, 1, TILE_FIRE_1);


	// Строка 2 (y = 20)
	map_fill_tiles(map, 3, 20, 1, 1, TILE_FIRE_1);
	map_fill_tiles(map, 4, 20, 1, 1, TILE_FIRE_2);
	map_fill_tiles(map, 6, 20, 1, 1, TILE_FIRE_2);
	map_fill_tiles(map, 7, 20, 1, 1, TILE_FIRE_1);
	map_fill_tiles(map, 9, 20, 1, 1, TILE_FIRE_1);
	map_fill_tiles(map, 10, 20, 1, 1, TILE_FIRE_2);
	map_fill_tiles(map, 12, 20, 1, 1, TILE_FIRE_2);
	map_fill_tiles(map, 13, 20, 1, 1, TILE_FIRE_1);
	map_fill_tiles(map, 15, 20, 1, 1, TILE_FIRE_1);
	map_fill_tiles(map, 16, 20, 1, 1, TILE_FIRE_2);

	fill_lava(map, 23, 20, 1, 4);
	fill_lava(map, 24, 20, 1, 4);
	fill_lava(map, 25, 20, 1, 4);
	fill_lava(map, 26, 20, 1, 4);
	fill_lava(map, 29, 20, 1, 4);
	fill_lava(map, 32, 20, 1, 4);
	fill_lava(map, 33, 20, 1, 4);
	fill_lava(map, 36, 20, 1, 4);


	// Строка 3 (y = 21)
	fill_lava(map, 6, 21, 1, 4);
	fill_lava(map, 7, 21, 1, 4);
	fill_lava(map, 9, 21, 1, 4);
	fill_lava(map, 10, 21, 1, 4);
	fill_lava(map, 12, 21, 1, 4);
	fill_lava(map, 13, 21, 1, 4);

	fill_lava(map, 23, 21, 1, 4);
	fill_lava(map, 24, 21, 1, 4);
	fill_lava(map, 25, 21, 1, 4);
	fill_lava(map, 26, 21, 1, 4);
	fill_lava(map, 29, 21, 1, 4);
	fill_lava(map, 32, 21, 1, 4);
	fill_lava(map, 33, 21, 1, 4);
	fill_lava(map, 36, 21, 1, 4);


	// Строка 4 (y = 22)
	fill_lava(map, 6, 22, 1, 0);
	fill_lava(map, 7, 22, 1, 0);
	fill_lava(map, 9, 22, 1, 0);
	fill_lava(map, 10, 22, 1, 0);
	fill_lava(map, 12, 22, 1, 0);
	fill_lava(map, 13, 22, 1, 0);

	fill_lava(map, 23, 22, 1, 0);
	fill_lava(map, 24, 22, 1, 0);
	fill_lava(map, 25, 22, 1, 0);
	fill_lava(map, 26, 22, 1, 0);
	fill_lava(map, 29, 22, 1, 0);
	fill_lava(map, 32, 22, 1, 0);
	fill_lava(map, 33, 22, 1, 0);
	fill_lava(map, 36, 22, 1, 0);


	// Строка 5 (y = 23)
	fill_lava(map, 6, 23, 1, 1);
	fill_lava(map, 7, 23, 1, 1);
	fill_lava(map, 9, 23, 1, 1);
	fill_lava(map, 10, 23, 1, 1);
	fill_lava(map, 12, 23, 1, 1);
	fill_lava(map, 13, 23, 1, 1);

	fill_lava(map, 24, 23, 1, 1);
	fill_lava(map, 32, 23, 1, 1);
	fill_lava(map, 33, 23, 1, 1);
	build_stairs(map, 19, 19, SCREEN_ROWS - 19);

	map_fill_tiles(map, 1, 9, 9, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 19, 9, 2, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 35, 9, 4, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 29, 10, 2, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 4, 11, 1, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 23, 11, 2, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 10, 12, 2, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 30, 12, 1, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 14, 13, 1, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 8, 14, 2, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 25, 14, 2, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 35, 15, 2, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 3, 16, 2, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 30, 16, 1, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 10, 17, 1, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 30, 17, 1, 1, TILE_HALF_WALL);

}

/**
 * @brief Создает комнату 6.4 шестого уровня игры
 * @param map Указатель на карту
 */
void room_6_4(int *map)
{
	room_5_4(map);
}

/**
 * @brief Создает комнату 6.5 шестого уровня игры
 * @param map Указатель на карту
 */
void room_6_5(int *map)
{
	room_4_3(map);
}

/**
 * @brief Создает комнату 6.7 шестого уровня игры
 * @param map Указатель на карту
 */
void room_6_7(int *map)
{
	room_6_2(map);
	map_fill_tiles(map, 19, 0, 2, 4, TILE_WALL);
	map_fill_tiles(map, 19, 4, 1, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 20, 4, 1, 1, TILE_WALL);
	map_fill_tiles(map, 19, 5, 2, 4, TILE_EMPTY);
}

/**
 * @brief Создает комнату 6.8 шестого уровня игры
 * @param map Указатель на карту
 */
void room_6_8(int *map)
{
	room_6_3(map);

	build_stairs(map, 19, 0, 9);
}

/**
 * @brief Создает комнату 6.10 шестого уровня игры
 * @param map Указатель на карту
 */
void room_6_10(int *map)
{
	int tiles[] = { TILE_WALL, TILE_HALF_WALL };
	map_fill_tiles(map, 0, 0, SCREEN_COLS, SCREEN_ROWS, TILE_EMPTY);
	map_fill_tiles(map, 0, 0, SCREEN_COLS, 4, TILE_WALL);
	map_fill_chessorder(map, 0, 4, SCREEN_COLS, 1, tiles, 2);
	build_stairs(map, 19, 0, 9);

	map_fill_tiles(map, 0, 9, SCREEN_COLS, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 0, 9, 3, 1, TILE_WALL);
	map_fill_tiles(map, 0, 10, 2, 1, TILE_WALL);
	map_fill_tiles(map, 0, 11, 1, 14, TILE_WALL);
	map_fill_tiles(map, 36, 9, 4, 1, TILE_WALL);
	map_fill_tiles(map, 37, 10, 3, 1, TILE_WALL);
	map_fill_tiles(map, 38, 11, 2, 1, TILE_WALL);
	map_fill_tiles(map, 39, 12, 1, 13, TILE_WALL);
	map_fill_tiles(map, 0, 20, 3, 1, TILE_WALL);
	map_fill_tiles(map, 37, 20, 3, 1, TILE_WALL);
	map_fill_tiles(map, 0, 21, 5, 2, TILE_WALL);
	map_fill_tiles(map, 35, 21, 5, 2, TILE_WALL);
	map_fill_tiles(map, 0, 23, SCREEN_COLS, 2, TILE_WALL);

	map_fill_tiles(map, 12, 15, 16, 1, TILE_HALF_WALL);
	build_stairs(map, 12, 9, 6);
	build_stairs(map, 26, 9, 6);
	map_fill_tiles(map, 15, 15, 1, 1, TILE_TRACK_START_2);
	map_fill_tiles(map, 16, 15, 2, 1, TILE_TRACK_2);
	map_fill_tiles(map, 18, 15, 1, 1, TILE_TRACK_END_2);
	map_fill_tiles(map, 21, 15, 1, 1, TILE_TRACK_START_2);
	map_fill_tiles(map, 22, 15, 2, 1, TILE_TRACK_2);
	map_fill_tiles(map, 24, 15, 1, 1, TILE_TRACK_END_2);
	build_stairs(map, 19, 15, 3);

	map_fill_tiles(map, 7, 18, 25, 1, TILE_HALF_WALL);
	map_fill_tiles(map, 2, 18, 4, 1, TILE_PLATFORM_2);
	map_fill_tiles(map, 33, 18, 5, 1, TILE_PLATFORM_2);
	map_fill_tiles(map, 11, 18, 1, 1, TILE_WALL);
	map_fill_tiles(map, 27, 18, 1, 1, TILE_WALL);
	build_door(map, 11, 19, 4);
	build_door(map, 27, 19, 4);
	build_stairs(map, 19, 23, 2);
}

/**
 * @brief Создает комнату 6.11 шестого уровня игры
 * @param map Указатель на карту
 */
void room_6_11(int *map)
{
	room_6_7(map);
	map_fill_tiles(map, 14, 5, 1, 4, TILE_EMPTY);
	map_fill_tiles(map, 26, 5, 1, 4, TILE_EMPTY);
	map_fill_tiles(map, 36, 5, 1, 4, TILE_WALL);
}




