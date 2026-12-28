#ifndef PLAYER_H
#define PLAYER_H
#include "engine/engine.h"

int player_register_states();

void player_restart();

void player_start_touch_enemy(object_t *obj);

void player_touch_enemy(object_t *obj);

#endif
