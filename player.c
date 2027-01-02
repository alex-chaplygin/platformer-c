#include <stdio.h>
#include <stdlib.h>
#include "engine/engine.h"
#include "mont.h"

/// Максимальное число кадров в анимации игрока
#define MAX_FRAMES 16
/// Глобальный объект игрока
object_t *player_object;

/**
 * Функция загрузки кадров и регистрации
 * состояния игрока
 *
 * @param id идентификатор состояния
 * @param name имя файлов кадров
 * @param count число кадров
 * @param speed скорость смены кадров
 * @param f однократная функция
 * @param f2 многократная функция
 * @return 1 при успехе, 0 при ошибке
 */
void add_player_state(int id, const char *name, int count, int speed, void *f, void *f2)
{
    image_t *frames[MAX_FRAMES];
    char path[64];

    for (int i = 0; i < count; i++) {
        snprintf(path, sizeof(path), "images/player/%s_%d.png", name, i);
        frames[i] = load_image(path);
    }
    animation_t *anim = create_animation(frames, count, speed, 1);
    register_state(id, anim, NULL, f, f2);
}

/**
 * Однократное действие при попадании игрока в огонь (состояние PLAYER_FIRE).
 * Останавливает горизонтальное движение и задает угольку скорость подъема вверх.
 * @param obj указатель на объект игрока
 */
void player_fire_first(object_t *obj)
{
    set_velocity(obj, vec3_create(0, PLAYER_FIRE_SPEED, 0));
}

/**
 * регистрирует все состояния игрока
 * регистрирует все функции столкновений
 * создает объект игрока
 */
void init_player()
{
    add_player_state(PLAYER_STAND_RIGHT, "hero_stand_right", 1, 6, NULL, NULL);
    add_player_state(PLAYER_STAND_LEFT,  "hero_stand_left",  1, 6, NULL, NULL);
    add_player_state(PLAYER_WALK_RIGHT,  "hero_walk_right",  4, 6, NULL, NULL);
    add_player_state(PLAYER_WALK_LEFT,   "hero_walk_left",   4, 6, NULL, NULL);
    add_player_state(PLAYER_JUMP_RIGHT,  "hero_jump_right",  1, 6, NULL, NULL);
    add_player_state(PLAYER_JUMP_LEFT,   "hero_jump_left",   1, 6, NULL, NULL);
    add_player_state(PLAYER_LADDER,      "hero_climb",       2, 8, NULL, NULL);
    add_player_state(PLAYER_ROPE,        "hero_rope",        2, 8, NULL, NULL);
    add_player_state(PLAYER_FIRE,        "hero_fire",        2, 8, NULL, NULL);
    add_player_state(PLAYER_ENEMY,       "hero_enemy",       2, 8, NULL, NULL);
    add_player_state(PLAYER_SPLAT,       "hero_splat",       2, 8, NULL, NULL);
    player_object = create_object(PLAYER_ID, vec3_create(100, 494, 1), PLAYER_STAND_RIGHT);
    set_player_object(player_object);
}
