/**
 * @file engine.c
 * @brief Реализация главного модуля движка: мир из комнат и системы координат.
 */

#include <stdlib.h>
#include "world.h"
#include "map.h"

map_t **maps = NULL;      // матрица мира: world_rows * world_cols указателей на карты
int world_rows = 0;
int world_cols = 0;
int map_width = 0;           // размеры карты в тайлах
int map_height = 0;

/**
 * @brief Возвращает карту из клетки матрицы мира.
 * @param row Строка матрицы мира.
 * @param col Столбец матрицы мира.
 * @return Карта или NULL, если клетки нет в матрице или она пуста.
 */
map_t *get_map(int row, int col)
{
    if (!maps || row < 0 || row >= world_rows || col < 0 || col >= world_cols)
        return NULL;
    return maps[row * world_cols + col];
}

/**
 * @brief Задает число строк и столбцов в матрице мира. Все клетки пустые (NULL).
 * @param rows Число строк матрицы.
 * @param cols Число столбцов матрицы.
 */
void world_init(int rows, int cols)
{
    world_rows = rows;
    world_cols = cols;
    maps = calloc(rows * cols, sizeof(map_t *));
}

/**
 * @brief Задает размеры всех карт в тайлах.
 * @param width Ширина карты в тайлах.
 * @param height Высота карты в тайлах.
 */
void set_map_size(int width, int height)
{
    map_width = width;
    map_height = height;
}

/**
 * @brief Задает карту в матрице мира. Карту движок не копирует и не освобождает.
 * @param map Карта: массив height указателей на строки по width тайлов.
 * @param row Строка матрицы мира.
 * @param col Столбец матрицы мира.
 */
void set_map(map_t *map, int row, int col)
{
    if (!maps || row < 0 || row >= world_rows || col < 0 || col >= world_cols)
        return;
    maps[row * world_cols + col] = map;
}


/**
 * @brief Освобождает матрицу мира (сами карты не освобождаются).
 */
void world_free(void)
{
    free(maps);
    maps = NULL;
    world_rows = 0;
    world_cols = 0;
}

