#include <stddef.h>
#include <stdlib.h>
#include <stdint.h>
#include "collision.h"

// количество типов объектов, для которых определены коллизии
int num_object_types = 0;
// массив функций коллизий между объектами
collision_func_t *obj_collisions = NULL;
// массив функций коллизий с тайлами
collision_t *tile_collisions = NULL; 

/**
 * @brief Инициализирует массивы функций коллизий для объектов и тайлов.
 * 
 * @param num_obj_types количество типов объектов, для которых будут определены коллизии.
 */
void init_collisions(int num_obj_types)
{
    clear_collisions();
    if (num_obj_types <= 0)
        return;
    num_object_types = num_obj_types;
    obj_collisions = (collision_func_t *)calloc(num_object_types * num_object_types, sizeof(collision_func_t));
    tile_collisions = (collision_t *)calloc(num_object_types, sizeof(collision_t));
    if (!obj_collisions || !tile_collisions)
        clear_collisions();
}

/**
 * @brief Устанавливает функцию коллизии для указанного типа тайла.
 * 
 * @param type тип тайла.
 * @param func функция коллизии.
 */
void set_tile_collision_func(int type, collision_t func)
{
    if (!tile_collisions || type < 0 || type >= num_object_types)
        return;
    tile_collisions[type] = func;
}

/**
 * @brief Получает функцию коллизии для указанного типа тайла.
 * 
 * @param type тип тайла.
 * @return collision_t функция коллизии или NULL, если тип некорректен.
 */
collision_t get_tile_collision_func(int type)
{
    if (!tile_collisions || type < 0 || type >= num_object_types)
        return NULL;
    return tile_collisions[type];
}

/**
 * @brief Устанавливает функцию коллизии для двух типов объектов.
 * 
 * @param obj_type1 первый тип объекта.
 * @param obj_type2 второй тип объекта.
 * @param react_func функция на коллизию.
 */
void set_collision(int obj_type1, int obj_type2, collision_func_t react_func)
{
    if (!obj_collisions || obj_type1 < 0 || obj_type1 >= num_object_types || obj_type2 < 0 || obj_type2 >= num_object_types)
        return;
    size_t id1 = (size_t)obj_type1 * num_object_types + obj_type2;
    obj_collisions[id1] = react_func;
    if (obj_type1 != obj_type2) {
        size_t id2 = (size_t)obj_type2 * num_object_types + obj_type1;
        obj_collisions[id2] = react_func;
    }
}

/**
 * @brief Получает функцию коллизии для двух типов объектов.
 * 
 * @param obj_type1 первый тип объекта.
 * @param obj_type2 второй тип объекта.
 * @return collision_func_t функция коллизии или NULL, если типы некорректны.
 */
collision_func_t get_collision(int obj_type1, int obj_type2)
{
    if (!obj_collisions || obj_type1 < 0 || obj_type1 >= num_object_types ||  obj_type2 < 0 || obj_type2 >= num_object_types)
        return NULL;
    size_t id = (size_t)obj_type1 * num_object_types + obj_type2;
    return obj_collisions[id];
}

/**
 * @brief Освобождает память, выделенную для массивов функций коллизий.
 */
void clear_collisions()
{
    if (obj_collisions) {
        free(obj_collisions);
        obj_collisions = NULL;
    }
    if (tile_collisions) {
        free(tile_collisions);
        tile_collisions = NULL;
    }
    num_object_types = 0;
}
