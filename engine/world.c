/**
 * @file world.c
 * @brief Реализация функций игрового мира на основе двусвязного списка.
 */

#include <stdio.h>
#include <stdlib.h>
#include "world.h"

 // Указатель на первый элемент списка (голову) и счетчик объектов
object_t* head = NULL;
int object_count = 0;

/**
 * Функция добавления нового игрового объекта в начало двусвязного списка.
 * Выделяет память под объект, задаёт физические параметры, назначает
 * начальное состояние и создаёт спрайт с его анимацией.
 *
 * @param pos начальные координаты объекта
 * @param v начальная скорость объекта
 * @param a начальное ускорение объекта
 * @param state_id идентификатор начального состояния объекта
 * @return указатель на созданный объект или NULL при ошибке выделения памяти
 */
object_t* add_object(vec3_t pos, vec3_t v, vec3_t a, int state_id) 
{

    object_t* new_obj = (object_t*)malloc(sizeof(object_t));
    if (new_obj == NULL) 
        return NULL;

    new_obj->pos = pos;
    new_obj->v = v;
    new_obj->a = a;

    // Начальное состояние и спрайт с его анимацией
    new_obj->state = get_state(state_id);
    new_obj->sprite = NULL;
    if (new_obj->state != NULL && new_obj->state->animation != NULL) 
        new_obj->sprite = add_animation(new_obj->state->animation, pos.x, pos.y, pos.z);

    new_obj->next = head;
    new_obj->prev = NULL;

    if (head != NULL) 
        head->prev = new_obj;

    head = new_obj;
    object_count++;

    return new_obj;
}

/**
 * Функция удаления игрового объекта из двусвязного списка.
 * Перепривязывает соседние узлы, удаляет спрайт объекта и освобождает память.
 *
 * @param o указатель на удаляемый объект
 */
void remove_object(object_t* o)
{
    if (o == NULL) return;

    if (o == head) 
        head = o->next;

    if (o->prev != NULL) 
        o->prev->next = o->next;

    if (o->next != NULL)
        o->next->prev = o->prev;

    if (o->sprite != NULL) 
        remove_sprite(o->sprite);

    free(o);
    object_count--;
}

/**
 * Функция установки новой скорости игрового объекта.
 *
 * @param o указатель на игровой объект
 * @param v новый вектор скорости
 */
void set_velocity(object_t* o, vec3_t v) 
{
    if (o != NULL) 
        o->v = v;
}

/**
 * Функция установки нового ускорения игрового объекта.
 *
 * @param o указатель на игровой объект
 * @param a новый вектор ускорения
 */
void set_accel(object_t* o, vec3_t a) 
{
    if (o != NULL)
        o->a = a;
}

/**
 * Функция установки нового состояния игрового объекта.
 * Удаляет текущий спрайт объекта, назначает новое состояние,
 * создаёт спрайт с анимацией нового состояния и вызывает функцию first.
 *
 * @param o указатель на игровой объект
 * @param state указатель на новое состояние
 */
void object_set_state(object_t *o, int state)
{
    if (!o || !state)
        return;
    if (o->sprite)
        remove_sprite(o->sprite);
    o->sprite = NULL;
    o->state = get_state(state);
    if (o->state->animation)
        o->sprite = add_animation(o->state->animation, o->pos.x, o->pos.y, o->pos.z);
    if (o->state->first)
        o->state->first(o);
}

/**
 * Функция обновления состояния игрового объекта за один кадр.
 * Пересчитывает скорость и координаты объекта, обновляет позицию спрайта
 * и его анимацию, а также вызывает функцию update текущего состояния.
 *
 * @param o указатель на игровой объект
 */
void object_update(object_t *o)
{
    o->v = vec3_add(o->v, o->a);
    o->pos = vec3_add(o->pos, o->v);
    if (o->sprite) {
        move_sprite(o->sprite, o->pos.x, o->pos.y);
        update_animation(o->sprite->anim);
    }
    if (o->state && o->state->update)
        o->state->update(o);
}

/**
 * Функция обновления всех объектов игрового мира за один кадр.
 */
void world_update() 
{
    object_t* current = head;
    while (current != NULL) 
    {
        object_update(current);
        current = current->next;
    }
}

/**
 * Функция вывода координат и скоростей всех объектов мира в консоль.
 */
void world_print() 
{
    printf("--- Game World (objects: %d) ---\n", object_count);
    object_t* current = head;
    int i = 1;
    while (current != NULL) {
        printf("Object %d: Position (%.1f, %.1f, %.1f) | Velocity (%.1f, %.1f, %.1f)\n",
            i,
            current->pos.x, current->pos.y, current->pos.z,
            current->v.x, current->v.y, current->v.z);
        current = current->next;
        i++;
    }
    printf("----------------------------------\n\n");
}

/**
 * Функция полной очистки игрового мира.
 * Удаляет спрайты всех объектов, освобождает память двусвязного списка
 * и сбрасывает счётчик объектов.
 */
void world_free(void) 
{
    object_t* current = head;
    while (current != NULL) 
    {
        object_t* next_obj = current->next; // Сохраняем указатель на следующий узел
        if (current->sprite != NULL) 
            remove_sprite(current->sprite);

        free(current); // Освобождаем текущий
        current = next_obj;
    }
    head = NULL;
    object_count = 0;
}
