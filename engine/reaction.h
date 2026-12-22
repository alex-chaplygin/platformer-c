#ifndef REACTION_H
#define REACTION_H

/**
 * @file reaction.h
 * @brief Модуль регистрации и поиска реакций на столкновения объектов.
 */

struct object;
typedef struct object object_t;

/**
 * @brief Тип функции-обработчика взаимодействия двух объектов.
 */
typedef void (*reaction_func_t)(object_t *o1, object_t *o2);

/**
 * @brief Регистрирует реакцию на взаимодействие объектов с типами obj_type1 и obj_type2.
 *
 * Повторный вызов для той же пары типов (в любом порядке) перезаписывает реакцию.
 * Передача react_func == NULL удаляет зарегистрированную реакцию.
 *
 * @param obj_type1 Тип первого объекта.
 * @param obj_type2 Тип второго объекта.
 * @param react_func Функция-обработчик столкновения или NULL для удаления.
 */
void set_reaction(int obj_type1, int obj_type2, void (*react_func)(object_t *o1, object_t *o2));

/**
 * @brief Возвращает зарегистрированный обработчик для упорядоченной пары типов (obj_type1, obj_type2).
 *
 * Если реакция зарегистрирована в обратном порядке (obj_type2, obj_type1), возвращает NULL,
 * чтобы вызывающая сторона могла проверить обратную пару и передать объекты в нужном порядке.
 *
 * @param obj_type1 Тип первого объекта.
 * @param obj_type2 Тип второго объекта.
 * @return Указатель на функцию-обработчик либо NULL, если реакция не задана.
 */
reaction_func_t get_reaction(int obj_type1, int obj_type2);

/**
 * @brief Очищает хэш-таблицу реакций и освобождает всю занятую память.
 */
void clear_reactions(void);

#endif
