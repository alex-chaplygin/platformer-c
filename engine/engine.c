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
/// объект игрока
object_t *player = NULL;
/// пользовательская функция смены карты
void (*onchange_map)();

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
 * Задать функцию, которая вызывается при смене карты
 *
 * @param func функция, параметры: бывшая карта и новая карта
 */
void set_onchange_map(void (*func)())
{
    onchange_map = func;
}

/**
 * Задать объект игрока, его карта становится текущей
 *
 * @param obj объект игрока
 */
void set_player_object(object_t *obj)
{
    player = obj;
}

/**
 * Перейти на другую карту, если игрок целиком вышел за пределы текущей
 */
void check_change_map()
{
    if (!player)
	return;
    image_t *im = player->state->animation->frames[0];
    int x = player->pos.x;
    int y = player->pos.y;

    if (x + image_width(im) > 0 && x < map_width * tile_width &&
        y + image_height(im) > 0 && y < map_height * tile_height)
        return;
    if (onchange_map != NULL)
        onchange_map();
}

/** 
 * Проверить на столкновение объекта с тайлами карты.
 * Вызвать функцию обработчик
 *
 * @param obj объект
 */
void check_tile_collision(object_t *obj)
{
    form_t *form = get_current_form(obj);
    if (!form)
	return;
    collision_t func = get_tile_collision_func(obj->type);
    if (!func)
	return;
    image_t *im = animation_image(obj->state->animation);
    // левый верхний угол области пересечений
    int lx = obj->pos.x / tile_width;
    int ly = obj->pos.y / tile_height;
    // правый нижний угол области пересечений
    int rx = (obj->pos.x + im->width) / tile_width;
    int ry = (obj->pos.y + im->height) / tile_height;
    int tile;
    for (int y = ly; y <= ry; y++)
	for (int x = lx; x <= rx; x++) {
	    tile = current_map->tiles[y * current_map->width + x];
	    if (!tile)
		continue;
	    if (!form_intersects_rect(form, obj->pos.x, obj->pos.y, x * tile_width, y * tile_height, tile_width, tile_height))
		continue;
	    func(obj, current_map, x, y, tile);
	    // функция могла удалить объект
            if (obj->current_state == -1)
                return;
	}
}

/**
 * Обновить мир за один кадр: глобальные объекты, затем объекты текущей карты.
 */
void world_update()
{
    object_list_t *objects = current_map->objects;
    for (object_t *o = objects->head; o != NULL; o = o->next)
        object_update(o);
    check_tile_collision(player);
    list_remove_objects(objects);
    check_change_map();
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
}
