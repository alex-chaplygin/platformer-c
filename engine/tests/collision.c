#include <stdio.h>
#include "../collision.h"
#include "test.h"

void tile_func_1(object_t *o, map_t *m, int tx, int ty, int tile) {}
void tile_func_2(object_t *o, map_t *m, int tx, int ty, int tile) {}
void obj_func_1(object_t *o1, object_t *o2) {}
void obj_func_2(object_t *o1, object_t *o2) {}

/**
 * @brief Тестирует инициализацию коллизий при корректных данных
 */
void test_init_valid()
{
    printf("test_init_valid\n");
    init_collisions(10);
    ASSERT(get_tile_collision_func(5) == NULL);
    ASSERT(get_collision(2, 3) == NULL);
    clear_collisions();
}

/**
 * @brief Тестирует инициализацию коллизий при некорректных данных
 */
void test_init_invalid()
{
    printf("test_init_invalid\n");
    init_collisions(0);
    init_collisions(-5);
    ASSERT(get_tile_collision_func(0) == NULL);
}

/**
 * @brief Тестирует установку и получение функций коллизий для тайлов
 */
void test_tile_set_and_get()
{
    printf("test_tile_set_and_get\n");
    init_collisions(5);
    set_tile_collision_func(2, tile_func_1);
    ASSERT(get_tile_collision_func(2) == tile_func_1);
    ASSERT(get_tile_collision_func(3) == NULL);
    clear_collisions();
}

/**
 * @brief Тестирует перезапись и установку NULL функций коллизий для тайлов
 */
void test_tile_overwrite_and_null()
{
    printf("test_tile_overwrite_and_null\n");
    init_collisions(5);
    set_tile_collision_func(1, tile_func_1);
    set_tile_collision_func(1, tile_func_2);
    ASSERT(get_tile_collision_func(1) == tile_func_2);
    set_tile_collision_func(1, NULL);
    ASSERT(get_tile_collision_func(1) == NULL);
    clear_collisions();
}

/**
 * @brief Тестирует границы при установке и получении функций коллизий для тайлов
 */
void test_tile_bounds()
{
    printf("test_tile_bounds\n");
    init_collisions(5);
    set_tile_collision_func(-1, tile_func_1);
    set_tile_collision_func(100, tile_func_1);
    ASSERT(get_tile_collision_func(-1) == NULL);
    ASSERT(get_tile_collision_func(100) == NULL);
    clear_collisions();
}

/**
 * @brief Тестирует установку и получение функций коллизий для объектов
 */
void test_obj_set_get()
{
    printf("test_obj_set_get\n");
    init_collisions(10);
    set_collision(2, 3, obj_func_1);
    ASSERT(get_collision(2, 3) == obj_func_1);
    ASSERT(get_collision(3, 2) == obj_func_1);
    ASSERT(get_collision(2, 4) == NULL);
    ASSERT(get_collision(3, 3) == NULL);
    clear_collisions();
}

/**
 * @brief Тестирует перезапись и установку NULL функций коллизий для объектов
 */
void test_obj_overwrite_null()
{
    printf("test_obj_overwrite_null\n");
    init_collisions(5);
    set_collision(1, 2, obj_func_1);
    set_collision(1, 2, obj_func_2);
    ASSERT(get_collision(1, 2) == obj_func_2);
    ASSERT(get_collision(2, 1) == obj_func_2);
    set_collision(1, 2, NULL);
    ASSERT(get_collision(1, 2) == NULL);
    ASSERT(get_collision(2, 1) == NULL);
    clear_collisions();
}

/**
 * @brief Тестирует границы при установке и получении функций коллизий для объектов
 */
void test_obj_bounds()
{
    printf("test_obj_bounds\n");
    init_collisions(5);
    set_collision(-1, 2, obj_func_1);
    set_collision(1, 100, obj_func_1);
    set_collision(100, 100, obj_func_1 );
    ASSERT(get_collision(-1, 2) == NULL);
    ASSERT(get_collision(1, 100) == NULL);
    ASSERT(get_collision(100, 100) == NULL);
    clear_collisions();
}

int main()
{
    test_init_valid();
    test_init_invalid();
    test_tile_set_and_get();
    test_tile_overwrite_and_null();
    test_tile_bounds();
    test_obj_set_get();
    test_obj_overwrite_null();
    test_obj_bounds();
    return 0;
}
