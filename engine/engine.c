/**
 * @file engine.c
 * @brief Главный модуль движка: мир из комнат, список глобальных объектов.
 */

#include <stdlib.h>
#include "engine.h"

#define TILE_SIZE 32 

/// матрица мира: world_rows * world_cols указателей на карты
map_t **maps = NULL;
/// число строк в матрице карт
int world_rows = 0;
/// число столбцов в матрице карт
int world_cols = 0;
/// ширина каждой карты в тайлах
int map_width = 0;
/// высота каждой карты в тайлах
int map_height = 0;
/// список объектов мира
object_list_t *objects;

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
    objects = create_object_list();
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
    list_free(objects);
}

/**
 * @file   engine.c
 * @author alex <alex@alex-home>
 * @date   Fri Dec 11 07:38:41 2026
 * 
 * @brief  Главный модуль игрового движка
 * 
 */

/** 
 * Добавить объект в мир
 *
 * @param obj объект
 */
void add_object(object_t *obj)
{
    list_add_object(objects, obj);
}

/** 
 * Пометить объект мира на удаление после обхода списка.
 *
 * @param obj объект
 */
void remove_object(object_t *obj)
{
    list_remove_object(objects, obj);
}

/** 
 * получить тайл по мировым координатам
 *
 * @param wx, wy мировые координаты
 */
int get_tile(int wx, int wy)
{
	if (wx <= 0 || wy <= 0 || map_width <= 0 || map_height <= 0)
        return 0;
	int map_col = wx / (map_width * TILE_SIZE);
	int map_row = wy / (map_height * TILE_SIZE);
	if (map_col > world_cols || map_row > world_rows)
        return 0;
	int x = wx % (map_width * TILE_SIZE);
	int y = wy % (map_height * TILE_SIZE);
	return get_map_tile(get_map(map_col, map_row), x, y);
}
   
/**
 * @brief Возвращает тайл карты в конце вектора, начало которого - точка (x, y).
 * @param x Начало вектора, глобальная координата x в пикселях.
 * @param y Начало вектора, глобальная координата y в пикселях.
 * @param vx Компонента вектора по x.
 * @param vy Компонента вектора по y.
 * @return Код тайла или 0 (пустота), если точка за пределами карты.
 */
int get_vector_tile(int x, int y, int vx, int vy)
{
	return get_tile(x + vx, y + vy);
}

/**
 * Обновляет объекты игрового мира за один кадр.
 * После обхода удаляет помеченные объекты и их спрайты.
 */
void world_update() 
{
    object_t* current = objects->head;
    while (current != NULL) 
    {
        object_update(current);
        current = current->next;
    }
    list_remove_objects(objects);
}

/** 
 * Главный цикл движка
 */
void engine_run()
{
    while (!is_quit()) 
    {
        world_update(); // обновляет все объекты
        draw_screen();  // фон + спрайты
        update_window();
    }
    destroy_window();
}
