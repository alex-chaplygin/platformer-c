#ifndef COLLISION_H
#define COLLISION_H

typedef struct object object_t; //предварительное объявление структуры object_t
typedef struct map map_t; //предварительное объявление структуры map_t

/**
 * @brief Тип функции коллизии для тайлов.
 * 
 * @param obj указатель на объект, который столкнулся с тайлом.
 * @param map указатель на карту, на которой произошло столкновение.
 * @param tile_x координата X тайла.
 * @param tile_y координата Y тайла.
 * @param tile_type тип тайла.
 */
typedef void (*collision_t)(object_t *obj, map_t *map, int tile_x, int tile_y, int tile_type);

/**
 * @brief Тип функции коллизии для объектов.
 * 
 * @param o1 указатель на первый объект.
 * @param o2 указатель на второй объект.
 */
typedef void (*collision_func_t)(object_t *o1, object_t *o2);

void init_collisions(int num_obj_types);
void set_tile_collision_func(int type, collision_t func);
collision_t get_tile_collision_func(int type);
void set_collision(int obj_type1, int obj_type2, collision_func_t react_func);
collision_func_t get_collision(int obj_type1, int obj_type2);
void clear_collisions();

#endif