/**
 * @file   states.c
 * @author alex <alex@alex-home>
 * @date   Fri Dec 11 07:45:36 2026
 * 
 * @brief  Регистрация и хранения состояний
 * 
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "engine.h"

state_t states[MAX_STATES];

/**
 * Функция регистрации состояния по идентификатору
 *
 * @param id идентификатор состояния
 * @param a указатель на анимацию состояния
 * @param f функция, выполняемая при первом переходе в состояние
 * @param u функция обновления состояния
 */
void register_state(int id, animation_t *a, form_t *forms, action_f f, action_f u)
{
    if (id < 0 || id >= MAX_STATES)
        return;
    state_t *s = states + id;
    s->animation = a;
    if (!a || !forms)
	s->forms = forms;
    else {
	int size = a->frame_count * sizeof(form_t);
	s->forms = malloc(size);
	memcpy(s->forms, forms, size);
    }
    s->first = f;
    s->update = u;
}

/**
 * Функция получения состояния по идентификатору
 *
 * @param id идентификатор состояния
 * @return указатель на структуру состояния или NULL, если идентификатор некорректен
 */
state_t *get_state(int id)
{
    if (id < 0 || id >= MAX_STATES)
        return NULL;
    return states + id;
}
