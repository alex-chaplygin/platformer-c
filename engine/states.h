#ifndef STATES_H
#define STATES_H

/**
 * Максимальное количество состояний, которое может хранить реестр
 */
#define MAX_STATES 64

/**
 * Тип указателя на функцию действия, выполняемого над игровым объектом.
*/
typedef void (*action_f)(object_t *);

/**
 * Функция, выполняемая при первом переходе объекта в состояние.
 *
 * @param obj Указатель на игровой объект.
 */
void first (object_t *obj);

/**
 * Структура состояния игрового объекта.
 *
 * @param animation Указатель на анимацию состояния.
 * @param first Функция, выполняемая при первом переходе в состояние.
 * @param update Функция обновления состояния на каждом кадре.
 */
typedef struct {
    animation_t *animation; 
    action_f first; 
    action_f update;  
} state_t;

void register_state(int id, animation_t *a, action_f f, action_f u);

state_t *get_state(int id);

#endif
