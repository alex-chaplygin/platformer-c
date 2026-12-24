#include <stdio.h>
#include <stdlib.h>
#include "../engine.h"
#include "test.h"

// Заглушка для удаления объекта без спрайта
void delete_object(object_t *obj)
{
    free(obj);
}

// Подсчёт количества объектов в списке
static int count_objects(object_list_t *list)
{
    int count = 0;
    for (object_t *obj = list->head; obj != NULL; obj = obj->next)
        count++;
    return count;
}

// Создание списка из трёх объектов для тестов
static object_list_t *create_test_list()
{
    object_list_t *list = create_object_list();

    for (int i = 0; i < 3; i++)
        list_add_object(list, calloc(1, sizeof(object_t)));
    return list;
}

/** 
 * Создать список из 3 объектов
 * Удалить 2-й объект
 * Проверить, что число элементов в списке равно 3
 */
void test_remove_object()
{
    printf("test_remove_object\n");
    object_list_t *list = create_test_list();
    object_t *first = list->head;
    object_t *second = first->next;
    object_t *third = list->tail;

    list_remove_object(list, second); // Помечаем объект на удаление
    ASSERT(count_objects(list) == 3);
    ASSERT(second->current_state == -1);

    // Проверка сохранения связей между объектами
    ASSERT(first->next == second);
    ASSERT(second->prev == first);
    ASSERT(second->next == third);
    ASSERT(third->prev == second);
    list_free(list);
}

/** 
 * Создать список из 3 объектов
 * Удалить 2-й объект
 * Выполнить полное удаление
 * Проверить, что число элементов в списке равно 2
 */
void test_remove_objects()
{
    printf("test_remove_objects\n");
    object_list_t *list = create_test_list();
    object_t *first = list->head;
    object_t *third = list->tail;

    list_remove_object(list, first->next);
    list_remove_objects(list); // Удаляем помеченные объекты
    ASSERT(count_objects(list) == 2);
    ASSERT(list->head == first);
    ASSERT(list->tail == third);

    // Проверка связей после удаления второго объекта
    ASSERT(first->next == third);
    ASSERT(third->prev == first);
    list_free(list);
}

int main()
{
    test_remove_object();
    test_remove_objects();
    return 0;
}
