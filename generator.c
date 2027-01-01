#include "engine/engine.h"
#include "generator.h"

/** 
 * Установить тайл карты
 *
 * @param map карта
 * @param row строка 
 * @param col столбец
 * @param tile тайл
 */
void map_set_tile(int *map, int row, int col, int tile)
{
    map[row * SCREEN_COLS + col] = tile;
}

/** 
 * @brief Заполняет область карты указанным тайлом
 * @param map Указатель на карту
 * @param x Координата X начала области
 * @param y Координата Y начала области
 * @param fill_width Ширина области
 * @param fill_height Высота области
 * @param tile Тайл для заполнения
 */
void map_fill_tiles(int *map, int x, int y, int fill_width, int fill_height, int tile) 
{
    for (int row = y; row < y + fill_height; row++)
        for (int col = x; col < x + fill_width; col++)
            if (row >= 0 && row < SCREEN_ROWS && col >= 0 && col < SCREEN_COLS)
                map_set_tile(map, row, col, tile);
}

/**
 * @brief Заполняет область карты тайлами в шахматном порядке
 * @param map Указатель на карту
 * @param x Координата X начала области
 * @param y Координата Y начала области
 * @param fill_width Ширина области
 * @param fill_height Высота области
 * @param tiles Массив тайлов для заполнения
 * @param tile_count Количество тайлов в массиве
 */
void map_fill_chessorder(int *map, int x, int y, int fill_width, int fill_height, int *tiles, int tile_count) 
{
    for (int row = y; row < y + fill_height; row++)
        for (int col = x; col < x + fill_width; col++)
            if (row >= 0 && row < SCREEN_ROWS && col >= 0 && col < SCREEN_COLS) {
                int index = ((row - y) + (col - x)) % tile_count;
                map_set_tile(map, row, col, tiles[index]);
            }
}

/**
 * @brief Создает платформу на карте
 * @param map Указатель на карту
 * @param x Координата X начала платформы
 * @param y Координата Y начала платформы
 * @param length Длина платформы
 */
void build_platform(int *map, int x, int y, int length) 
{
    if (length <= 0)
        return;
    map_fill_tiles(map, x, y, length, 1, TILE_PLATFORM);
}

/**
 * @brief Создает веревку на карте
 * @param map Указатель на карту
 * @param x Координата X начала веревки
 * @param y Координата Y начала веревки
 * @param length Длина веревки
 */
void build_rope(int *map, int x, int y, int length) 
{
    if (length <= 0)
        return;
    map_set_tile(map, y, x, TILE_ROPE_START);
    if (length > 1) 
        map_fill_tiles(map, x, y + 1, 1, length - 1, TILE_ROPE);
}

/**
 * @brief Создает шипы на карте
 * @param map Указатель на карту
 * @param x Координата X начала шипов
 * @param y Координата Y начала шипов
 * @param length Длина шипов
 */
void build_track(int *map, int x, int y, int length) 
{
    if (length <= 0)
        return;
    map_set_tile(map, y, x, TILE_TRACK_START);
    if (length > 2) 
        map_fill_tiles(map, x + 1, y, length - 2, 1, TILE_TRACK);
    if (length >= 2)
        map_set_tile(map, y, x + length - 1, TILE_TRACK_END);
}

/**
 * @brief Создает колонну
 * @param map Указатель на карту
 * @param x Координата X двери
 * @param y Координата Y двери
 * @param length Длина двери
 */
void build_column(int *map, int x, int y, int length) 
{
    if (length <= 0)
        return;
    map_fill_tiles(map, x, y, 1, length, TILE_DOOR);
}

/**
 * @brief Создает лестницу на карте
 * @param map Указатель на карту
 * @param x Координата X лестницы
 * @param y Координата Y лестницы
 * @param length Высота лестницы
 */
void build_stairs(int *map, int x, int y, int length)
{
    if (length <= 0)
        return;
    map_fill_tiles(map, x, y, 1, length, TILE_LADDER_LEFT);
    map_fill_tiles(map, x + 1, y, 1, length, TILE_LADDER_RIGHT);
    if (y > 0) {
        map_fill_tiles(map, x, y, 1, 1, TILE_LADDER_TOP_LEFT);
        map_fill_tiles(map, x + 1, y, 1, 1, TILE_LADDER_TOP_RIGHT);
    }
}

/**
 * @brief Заполняет участок строки повтором из четырёх тайлов пламени.
 * Участок должен целиком помещаться в матрице.
 * @param map Указатель на матрицу тайлов.
 * @param x Начальный столбец участка.
 * @param y Строка участка.
 * @param width Ширина участка в тайлах.
 * @param phase Неотрицательный сдвиг узора от начала участка.
 */
void fill_flames(int *map, int x, int y, int width, int phase)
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
void fill_lava(int *map, int x, int y, int width, int phase)
{
    const int tiles[] = {
        TILE_LAVA_BRICK_1, TILE_LAVA_BRICK_2, TILE_LAVA_BRICK_1, TILE_LAVA, TILE_LAVA_BRICK_3,
    };
    for (int col = x; col < x + width; col++)
        map_set_tile(map, y, col, tiles[(col + phase) % 5]);
}

/**
 * @brief Зеркально отражает построенную комнату по горизонтали
 * @param map Указатель на карту
 */
void map_mirror(int *map)
{
    for (int row = 0; row < SCREEN_ROWS; row++) {
        for (int col = 0; col < SCREEN_COLS / 2; col++) {
            int other = SCREEN_COLS - 1 - col;
            int tmp = map[row * SCREEN_COLS + col];
            map_set_tile(map, row, col, map[row * SCREEN_COLS + other]);
            map_set_tile(map, row, other, tmp);
        }
        for (int col = 0; col < SCREEN_COLS; col++) {
            switch (map[row * SCREEN_COLS + col]) {
            case TILE_LADDER_LEFT:
                map_set_tile(map, row, col, TILE_LADDER_RIGHT);
                break;
            case TILE_LADDER_RIGHT:
                map_set_tile(map, row, col, TILE_LADDER_LEFT);
                break;
            case TILE_LADDER_TOP_LEFT:
                map_set_tile(map, row, col, TILE_LADDER_TOP_RIGHT);
                break;
            case TILE_LADDER_TOP_RIGHT:
                map_set_tile(map, row, col, TILE_LADDER_TOP_LEFT);
                break;
            case TILE_COL_LEFT:
                map_set_tile(map, row, col, TILE_COL_RIGHT);
                break;
            case TILE_COL_RIGHT:
                map_set_tile(map, row, col, TILE_COL_LEFT);
                break;
            case TILE_TRACK_START:
                map_set_tile(map, row, col, TILE_TRACK_END);
                break;
            case TILE_TRACK_END:
                map_set_tile(map, row, col, TILE_TRACK_START);
                break;
            }
        }
    }
}
