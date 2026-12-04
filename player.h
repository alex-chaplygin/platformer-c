#ifndef PLAYER_H
#define PLAYER_H

#include "engine/graphics.h"

typedef struct player_t player_t;

player_t *player_create(int x, int y, int z);
void player_update(player_t *player, int **map, int cols, int rows);
void player_destroy(player_t *player);

#endif
