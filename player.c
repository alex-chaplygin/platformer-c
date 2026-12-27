#include <stdio.h>
#include <stdlib.h>
#include "engine/engine.h"
#include "mont.h"
#include "lives.h"
#include "player.h"

/// Максимальное число кадров в анимации игрока
#define MAX_FRAMES 16
/// Позиция, куда игрок попал в начале карты
vec3_t player_start_pos;
/// Состояние игрока в этой позиции
int player_start_state;

/**
 * Функция загрузки кадров и регистрации
 * состояния игрока
 *
 * @param id идентификатор состояния
 * @param name имя файлов кадров
 * @param count число кадров
 * @param speed скорость смены кадров
 * @return 1 при успехе, 0 при ошибке
 */
int add_player_state(int id, const char *name, int count, int speed)
{
    image_t *frames[MAX_FRAMES];
    char path[64];

    for (int i = 0; i < count; i++) {
        snprintf(path, sizeof(path), "images/player/%s_%d.png", name, i);
        frames[i] = load_image(path);
        if (!frames[i])
            return 0;
    }
    animation_t *anim = create_animation(frames, count, speed, 1);
    if (!anim)
        return 0;
    register_state(id, anim, NULL, NULL);
    return 1;
}

/**
 * Функция регистрации всех состояний игрока
 *
 * @return 1, если зарегистрированы все, иначе 0
 */
int player_register_states()
{
    return add_player_state(PLAYER_STAND_RIGHT, "hero_stand_right", 1, 6)
        && add_player_state(PLAYER_STAND_LEFT,  "hero_stand_left",  1, 6)
        && add_player_state(PLAYER_WALK_RIGHT,  "hero_walk_right",  4, 6)
        && add_player_state(PLAYER_WALK_LEFT,   "hero_walk_left",   4, 6)
        && add_player_state(PLAYER_JUMP_RIGHT,  "hero_jump_right",  1, 6)
        && add_player_state(PLAYER_JUMP_LEFT,   "hero_jump_left",   1, 6)
        && add_player_state(PLAYER_LADDER,      "hero_climb",       2, 8)
        && add_player_state(PLAYER_ROPE,        "hero_rope",        2, 8)
        && add_player_state(PLAYER_FIRE,        "hero_fire",        2, 8)
        && add_player_state(PLAYER_ENEMY,       "hero_enemy",       2, 8)
        && add_player_state(PLAYER_SPLAT,       "hero_splat",       2, 8);
}

/**
 * Сохранить позицию, куда игрок попал в начале карты.
 * Состояние зависит от того, как он пришел: по лестнице,
 * слева направо или справа налево.
 *
 * @param old бывшая карта
 * @param cur новая карта
 */
void player_change_map(map_t *old, map_t *cur)
{
    int state = player_obj->current_state;

    player_start_pos = player_obj->pos;
    if (state == PLAYER_LADDER)
        player_start_state = PLAYER_LADDER;
    else if (state == PLAYER_WALK_LEFT || state == PLAYER_JUMP_LEFT || state == PLAYER_STAND_LEFT)
        player_start_state = PLAYER_STAND_LEFT;
    else
        player_start_state = PLAYER_STAND_RIGHT;
}

/**
 * Перезапустить игрока: минус одна жизнь, игрок возвращается
 * в сохраненную позицию начала карты. Если жизней не осталось,
 * то аварийный выход из программы.
 */
void player_restart()
{
    remove_life();
    if (lives_count() == 0)
        exit(1);
    player_obj->pos = player_start_pos;
    set_velocity(player_obj, vec3_create(0, 0, 0));
    object_set_state(player_obj, player_start_state);
}

/**
 * Однократное действие при попадании игрока в огонь (состояние PLAYER_FIRE).
 * Останавливает горизонтальное движение и задает угольку скорость подъема вверх.
 * @param obj указатель на объект игрока
 */
void player_fire_first(object_t *obj)
{
    set_velocity(obj, vec3_create(0, 2, 0));
}
