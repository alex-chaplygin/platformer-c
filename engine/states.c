#include <stdio.h>
#include "world.h"
#include "graphics.h"
#include "states.h"

state_t states[MAX_STATES];

/**
 * Функция регистрации состояния по идентификатору
 *
 * @param id идентификатор состояния
 * @param name строка с названием состояния
 */
void register_state(int id, animation_t *a, action_f f, action_f u)
{
    if (id < 0 || id >= MAX_STATES)
        return;
    state_t *s = states + id;
    s->animation = a;
    s->first = f;
    s->update = u;
}

/**
 * Функция получения названия состояния по идентификатору
 *
 * @param id идентификатор состояния
 * @return указатель на строку с именем состояния или NULL, если состояние не зарегистрировано
 */
state_t *get_state(int id)
{
    if (id < 0 || id >= MAX_STATES)
        return NULL;
    return states + id;
}
