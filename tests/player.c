#include <stdio.h>
#include <string.h>
#include "../engine/engine.h"
#include "../engine/tests/test.h"
#include "../mont.h"
#include "../lives.h"
#include "../player.h"

/// Объект игрока, в реальной игре он определен в main.c
object_t *player_obj;
/// Объект игрока для тестов
object_t player;
/// Число жизней для заглушки
int test_lives;

// Заглушки функций, которые нужны модулю player

image_t *load_image(char *path)
{
    return NULL;
}

animation_t *create_animation(image_t **frames, int frame_count, int speed, int looping)
{
    return NULL;
}

void register_state(int id, animation_t *a, action_f f, action_f u)
{
}

vec3_t vec3_create(int x, int y, int z)
{
    vec3_t v = {x, y, z};

    return v;
}

void set_velocity(object_t *o, vec3_t v)
{
    o->v = v;
}

void object_set_state(object_t *o, int state)
{
    o->current_state = state;
}

void remove_life()
{
    test_lives--;
}

int lives_count()
{
    return test_lives;
}

/**
 * Создать игрока в позиции (100, 100), стоит вправо, 5 жизней
 */
void init_test()
{
    memset(&player, 0, sizeof(player));
    player_obj = &player;
    player_obj->pos = vec3_create(100, 100, 1);
    object_set_state(player_obj, PLAYER_STAND_RIGHT);
    test_lives = 5;
}

/**
 * Игрок пришел на карту в позиции (x, y) в состоянии state.
 * Затем он перемещается в другое место и меняет состояние.
 * Выполнить рестарт и проверить позицию и состояние.
 *
 * @param x координата, куда игрок попал в начале карты
 * @param y координата, куда игрок попал в начале карты
 * @param state состояние игрока при смене карты
 * @param expected ожидаемое состояние после рестарта
 */
void check_restart(int x, int y, int state, int expected)
{
    init_test();
    player_obj->pos = vec3_create(x, y, 1);
    object_set_state(player_obj, state);
    player_change_map(NULL, NULL);
    player_obj->pos = vec3_create(700, 500, 1);
    object_set_state(player_obj, PLAYER_FIRE);
    player_restart();
    ASSERT(player_obj->pos.x == x && player_obj->pos.y == y);
    ASSERT(player_obj->current_state == expected);
}

/**
 * Выполнить рестарт
 * Проверить, что число жизней уменьшилось на 1
 */
void test_remove_life()
{
    init_test();
    player_change_map(NULL, NULL);
    player_restart();
    ASSERT(lives_count() == 4);
}

/**
 * Игрок пришел слева
 * Проверить позицию и что состояние - стоит вправо
 */
void test_restart_from_left()
{
    check_restart(10, 200, PLAYER_WALK_RIGHT, PLAYER_STAND_RIGHT);
}

/**
 * Игрок пришел справа
 * Проверить позицию и что состояние - стоит влево
 */
void test_restart_from_right()
{
    check_restart(1200, 200, PLAYER_WALK_LEFT, PLAYER_STAND_LEFT);
}

/**
 * Игрок пришел сверху по лестнице
 * Проверить позицию и что состояние - на лестнице
 */
void test_restart_from_top()
{
    check_restart(300, 10, PLAYER_LADDER, PLAYER_LADDER);
}

/**
 * Игрок пришел снизу по лестнице
 * Проверить позицию и что состояние - на лестнице
 */
void test_restart_from_bottom()
{
    check_restart(300, 760, PLAYER_LADDER, PLAYER_LADDER);
}

int main()
{
    printf("lives\n");
    test_remove_life();
    printf("from left\n");
    test_restart_from_left();
    printf("from right\n");
    test_restart_from_right();
    printf("from top\n");
    test_restart_from_top();
    printf("from bottom\n");
    test_restart_from_bottom();
    return 0;
}
