/**
 * @file engine.c
 * @brief Главный модуль движка: матрица карт мира, глобальные объекты, главный цикл.
 */

#include <stdlib.h>
#include "engine.h"

/// ширина каждой карты в тайлах
int map_width;
/// высота каждой карты в тайлах
int map_height;
/// текущая карта
map_t *current_map = NULL;

/**
 * Задать размеры всех карт
 *
 * @param width ширина в тайлах
 * @param height высота в тайлах
 */
void set_map_size(int width, int height)
{
    map_width = width;
    map_height = height;
}

/**
 * Установить текущую карту
 *
 * @param map карта
 */
void set_current_map(map_t *map)
{
    current_map = map;
    set_screen(map->tiles, map_width, map_height);
}

/**
 * Получить текущую карту
 *
 * @return текущая карта
 */
map_t *get_current_map()
{
    return current_map;
}


/**
 * Обновить мир за один кадр: глобальные объекты, затем объекты текущей карты.
 */
void world_update()
{
    object_list_t *objects = current_map->objects;
    for (object_t *o = objects->head; o != NULL; o = o->next)
        object_update(o);
    list_remove_objects(objects);
}

/**
 * Главный цикл движка
 */
void engine_run()
{
    while (!is_quit()) {
        world_update();
        draw_screen();
        update_window();
    }
    destroy_window();
}
