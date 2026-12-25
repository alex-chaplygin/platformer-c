#include <assert.h>
#include <stdbool.h>
#include <stdio.h>

#include "image.h"
#include "animation.h"
#include "graphics.h"
#include "vec3.h"
#include "collision.h"
#include "object.h"
#include "objects_list.h"
#include "map.h"

/* Макросы-заглушки для недостающих функций движка */
#define STUB_VOID(name, params) void name params {}
#define STUB_CONST(name, ret, params, val) ret name params { return (val); }

/* Заглушки set_collision / get_collision с фиксированными значениями */
static int g_collision_value = 0;

/* Установить фиксированное состояние коллизии */
void set_collision(int value)
{
    g_collision_value = value;
}

/* Получить фиксированное состояние коллизии */
int get_collision(void)
{
    return g_collision_value;
}

/* Сигнатура пользовательского обработчика столкновения глобального и локального объектов */
typedef bool (*collision_callback_t)(const object_t *global_obj,
                                     const object_t *local_obj,
                                     const figure_t *a,
                                     const figure_t *b);

static int g_callback_calls = 0;

/* Пользовательская функция проверки столкновения с учётом заглушки get_collision() */
static bool user_collision_cb(const object_t *global_obj,
                               const object_t *local_obj,
                               const figure_t *a,
                               const figure_t *b)
{
    (void)global_obj;
    (void)local_obj;
    g_callback_calls++;
    if (get_collision() == 0)
        return false;
    return figures_intersect(a, b);
}

/* Проверка пары объектов: коллизия возможна только на одной карте */
static void check_object_against_map(const object_t *global_obj,
                                     const figure_t *global_fig,
                                     const map_t *global_map,
                                     const map_t *target_map,
                                     const object_t *local_obj,
                                     const figure_t *local_fig,
                                     collision_callback_t cb,
                                     bool *out_hit)
{
    *out_hit = false;
    if (global_map == NULL || target_map == NULL || global_map != target_map)
        return;
    if (cb != NULL && cb(global_obj, local_obj, global_fig, local_fig))
        *out_hit = true;
}

/* Сценарий 1: объекты на разных картах — столкновения нет, коллбэк не вызывается */
static void test_different_maps(void)
{
    map_t map0 = {0}, map1 = {0};
    object_t global_obj = {0}, local_obj = {0};
    rect_t r0 = {0, 0, 16, 16}, r1 = {0, 0, 16, 16};
    figure_t f0, f1;
    bool hit = true;

    assert(figure_create(&f0, &r0, 1));
    assert(figure_create(&f1, &r1, 1));

    g_callback_calls = 0;
    set_collision(1);
    check_object_against_map(&global_obj, &f0, &map0, &map1, &local_obj, &f1,
                             user_collision_cb, &hit);

    assert(!hit);
    assert(g_callback_calls == 0);

    figure_free(&f0);
    figure_free(&f1);
}

/* Сценарий 2: объекты на одной карте, прямоугольники не пересекаются */
static void test_same_map_no_intersection(void)
{
    map_t map0 = {0};
    object_t global_obj = {0}, local_obj = {0};
    rect_t r0 = {0, 0, 16, 16}, r1 = {100, 100, 16, 16};
    figure_t f0, f1;
    bool hit = true;

    assert(figure_create(&f0, &r0, 1));
    assert(figure_create(&f1, &r1, 1));

    g_callback_calls = 0;
    set_collision(1);
    check_object_against_map(&global_obj, &f0, &map0, &map0, &local_obj, &f1,
                             user_collision_cb, &hit);

    assert(!hit);
    assert(g_callback_calls == 1);

    figure_free(&f0);
    figure_free(&f1);
}

/* Сценарий 3: объекты на одной карте, прямоугольники пересекаются */
static void test_same_map_intersection(void)
{
    map_t map0 = {0};
    object_t global_obj = {0}, local_obj = {0};
    rect_t r0 = {0, 0, 16, 16}, r1 = {8, 8, 16, 16};
    figure_t f0, f1;
    bool hit = false;

    assert(figure_create(&f0, &r0, 1));
    assert(figure_create(&f1, &r1, 1));

    g_callback_calls = 0;
    set_collision(1);
    check_object_against_map(&global_obj, &f0, &map0, &map0, &local_obj, &f1,
                             user_collision_cb, &hit);

    assert(hit);
    assert(g_callback_calls == 1);

    figure_free(&f0);
    figure_free(&f1);
}

/* Точка входа модульного драйвера */
int main(void)
{
    test_different_maps();
    test_same_map_no_intersection();
    test_same_map_intersection();
    puts("object_collision tests OK");
    return 0;
}
