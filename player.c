#include <stdio.h>
#include <stdlib.h>
#include "engine/engine.h"
#include "mont.h"
#include "player.h"

/// Максимальное число кадров в анимации игрока
#define MAX_FRAMES 16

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

object_t *touched_enemy = NULL;
/** 
 * @brief Однократная функция состояния касания врага, перематывает анимацию на начало и проигрывает звук касания
 *
 * @param obj объект игрока
 */
void player_start_touch_enemy(object_t *obj)
{
    if (obj->sprite)
        obj->sprite->anim->current_frame=0;
    synth_play_note(NOTE_C4);
}

/** 
 * @brief Многократная функция состояния касания врага
 * 
 * @param obj объект игрока
*/
void player_touch_enemy(object_t *obj)
{
    animation_t *anim = obj->sprite->anim;
    if (anim->current_frame < anim->frame_count - 1)
        return;
    if (touched_enemy) 
    {
        remove_object(touched_enemy);
        touched_enemy = NULL;
    }
    player_restart();
}
