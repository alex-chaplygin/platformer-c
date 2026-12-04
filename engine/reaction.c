#include "reaction.h"
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

#define INITIAL_TABLE_CAPACITY 32

/**
 * @brief Узел односвязного списка (цепочки) для разрешения коллизий в бакете хэш-таблицы.
 */
typedef struct reaction_node {
    int obj_type1;
    int obj_type2;
    reaction_func_t func;
    struct reaction_node *next;
} reaction_node_t;

static reaction_node_t **g_buckets = NULL;
static size_t g_capacity = 0;
static size_t g_count = 0;

/**
 * @brief Вычисляет 64-битный хэш (SplitMix64) для упорядоченной пары типов (t1, t2).
 */
static size_t hash_pair(int t1, int t2)
{
    uint64_t x = ((uint64_t)(uint32_t)t1 << 32) | (uint64_t)(uint32_t)t2;
    x ^= x >> 30;
    x *= 0xbf58476d1ce4e5b9ULL;
    x ^= x >> 27;
    x *= 0x94d049bb133111ebULL;
    x ^= x >> 31;
    return (size_t)x;
}

/**
 * @brief Перестраивает хэш-таблицу с новой вместимостью (степень двойки),
 *        перераспределяя существующие узлы цепочек по новым бакетам.
 */
static bool rehash_table(size_t new_capacity)
{
    reaction_node_t **new_buckets = (reaction_node_t **)calloc(new_capacity, sizeof(reaction_node_t *));
    if (!new_buckets) {
        return false;
    }

    size_t mask = new_capacity - 1;
    for (size_t i = 0; i < g_capacity; i++) {
        reaction_node_t *cur = g_buckets[i];
        while (cur != NULL) {
            reaction_node_t *next = cur->next;
            size_t new_idx = hash_pair(cur->obj_type1, cur->obj_type2) & mask;
            cur->next = new_buckets[new_idx];
            new_buckets[new_idx] = cur;
            cur = next;
        }
    }

    free(g_buckets);
    g_buckets = new_buckets;
    g_capacity = new_capacity;
    return true;
}

/**
 * @brief Ищет узел с точной парой ключей (t1, t2) в цепочке соответствующего бакета.
 */
static reaction_node_t *find_node(int t1, int t2)
{
    if (!g_buckets || g_capacity == 0 || g_count == 0) {
        return NULL;
    }

    size_t idx = hash_pair(t1, t2) & (g_capacity - 1);
    for (reaction_node_t *cur = g_buckets[idx]; cur != NULL; cur = cur->next) {
        if (cur->obj_type1 == t1 && cur->obj_type2 == t2) {
            return cur;
        }
    }

    return NULL;
}

/**
 * @brief Удаляет узел с ключом (t1, t2) из цепочки бакета и освобождает его память.
 */
static void remove_entry(int t1, int t2)
{
    if (!g_buckets || g_capacity == 0 || g_count == 0) {
        return;
    }

    size_t idx = hash_pair(t1, t2) & (g_capacity - 1);
    reaction_node_t **pp = &g_buckets[idx];

    while (*pp != NULL) {
        reaction_node_t *cur = *pp;
        if (cur->obj_type1 == t1 && cur->obj_type2 == t2) {
            *pp = cur->next;
            free(cur);
            g_count--;
            return;
        }
        pp = &cur->next;
    }
}

void set_reaction(int obj_type1, int obj_type2, void (*react_func)(object_t *o1, object_t *o2))
{
    /* Передача NULL удаляет существующую реакцию для данной пары типов */
    if (react_func == NULL) {
        remove_entry(obj_type1, obj_type2);
        if (obj_type1 != obj_type2) {
            remove_entry(obj_type2, obj_type1);
        }
        return;
    }

    /* Удаляем запись с обратным порядком типов, чтобы не было дублирования реакции */
    if (obj_type1 != obj_type2) {
        remove_entry(obj_type2, obj_type1);
    }

    /* Если пара уже присутствует в цепочке — обновляем указатель на функцию */
    reaction_node_t *existing = find_node(obj_type1, obj_type2);
    if (existing) {
        existing->func = react_func;
        return;
    }

    /* Инициализация или рехеширование при коэффициенте загрузки >= 0.75 */
    if (g_capacity == 0) {
        if (!rehash_table(INITIAL_TABLE_CAPACITY)) {
            return;
        }
    } else if ((g_count + 1) * 4 >= g_capacity * 3) {
        (void)rehash_table(g_capacity * 2);
    }

    reaction_node_t *node = (reaction_node_t *)malloc(sizeof(reaction_node_t));
    if (!node) {
        return;
    }

    /* Вставка в голову цепочки бакета (разрешение коллизий методом цепочек) */
    size_t idx = hash_pair(obj_type1, obj_type2) & (g_capacity - 1);
    node->obj_type1 = obj_type1;
    node->obj_type2 = obj_type2;
    node->func = react_func;
    node->next = g_buckets[idx];
    g_buckets[idx] = node;
    g_count++;
}

reaction_func_t get_reaction(int obj_type1, int obj_type2)
{
    reaction_node_t *node = find_node(obj_type1, obj_type2);
    return node ? node->func : NULL;
}

void clear_reactions(void)
{
    if (g_buckets) {
        for (size_t i = 0; i < g_capacity; i++) {
            reaction_node_t *cur = g_buckets[i];
            while (cur != NULL) {
                reaction_node_t *next = cur->next;
                free(cur);
                cur = next;
            }
        }
        free(g_buckets);
    }

    g_buckets = NULL;
    g_capacity = 0;
    g_count = 0;
}
