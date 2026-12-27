#ifndef PLAYER_H
#define PLAYER_H
#include "engine/engine.h"

/// Объект игрока
extern object_t *player_obj;

int player_register_states();
void player_fire_first(object_t *obj);

// Уменьшает жизни, перемещает игрока в сохраненную позицию начала карты
// Если жизней 0, то аварийный выход из программы
void player_restart();

// Сохраняет позицию, куда попал игрок в начале карты
void player_change_map(map_t *old, map_t *cur);

#endif
