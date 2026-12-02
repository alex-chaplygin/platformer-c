#include "generator.h"

/** 
 * @brief Заполняет область карты указанным тайлом
 * @param map Указатель на карту
 * @param width Ширина карты
 * @param height Высота карты
 * @param x Координата X начала области
 * @param y Координата Y начала области
 * @param fill_width Ширина области
 * @param fill_height Высота области
 * @param tile Тайл для заполнения
 */
void map_fill_tiles(int **map, int width, int height, int x, int y, int fill_width, int fill_height, int tile) 
{
    for (int row = y; row < y + fill_height; row++)
        for (int col = x; col < x + fill_width; col++)
            if (row >= 0 && row < height && col >= 0 && col < width)
                map[row][col] = tile;
}

/**
 * @brief Заполняет область карты тайлами в шахматном порядке
 * @param map Указатель на карту
 * @param width Ширина карты
 * @param height Высота карты
 * @param x Координата X начала области
 * @param y Координата Y начала области
 * @param fill_width Ширина области
 * @param fill_height Высота области
 * @param tiles Массив тайлов для заполнения
 * @param tile_count Количество тайлов в массиве
 */
void map_fill_chessorder(int **map, int width, int height, int x, int y, int fill_width, int fill_height, int *tiles, int tile_count) 
{
    for (int row = y; row < y + fill_height; row++)
        for (int col = x; col < x + fill_width; col++)
            if (row >= 0 && row < height && col >= 0 && col < width) {
                int index = ((row - y) + (col - x)) % tile_count;
                map[row][col] = tiles[index];
	    }
}
/**
 * @brief Создает платформу на карте
 * @param map Указатель на карту
 * @param width Ширина карты
 * @param height Высота карты
 * @param x Координата X начала платформы
 * @param y Координата Y начала платформы
 * @param length Длина платформы
 */
void build_platform(int **map, int width, int height, int x, int y, int length) 
{
    if (length <= 0)
        return;
    map_fill_tiles(map, width, height, x, y, length, 1, TILE_PLATFORM);
}
/**
 * @brief Создает веревку на карте
 * @param map Указатель на карту
 * @param width Ширина карты
 * @param height Высота карты
 * @param x Координата X начала веревки
 * @param y Координата Y начала веревки
 * @param length Длина веревки
 */
void build_rope(int **map, int width, int height, int x, int y, int length) 
{
    if (length <= 0)
        return;
    map[y][x] = TILE_ROPE_START;
    if (length > 1) 
        map_fill_tiles(map, width, height, x, y + 1, 1, length - 1, TILE_ROPE);
}
/**
 * @brief Создает шипы на карте
 * @param map Указатель на карту
 * @param width Ширина карты
 * @param height Высота карты
 * @param x Координата X начала шипов
 * @param y Координата Y начала шипов
 * @param length Длина шипов
 */
void build_spikes(int **map, int width, int height, int x, int y, int length) 
{
    if (length <= 0)
        return;
    map[y][x] = TILE_SPIKE_START;
    if (length > 2) 
        map_fill_tiles(map, width, height, x + 1, y, length - 2, 1, TILE_SPIKE);
    if (length >= 2)
	map[y][x + length - 1] = TILE_SPIKE_END;
}
/**
 * @brief Создает дверь на карте
 * @param map Указатель на карту
 * @param width Ширина карты
 * @param height Высота карты
 * @param x Координата X двери
 * @param y Координата Y двери
 * @param length Длина двери
 */
void build_door(int **map, int width, int height, int x, int y, int length) 
{
    if (length <= 0)
        return;
    map_fill_tiles(map, width, height, x, y, 1, length, TILE_BLUE_DOOR);
}
