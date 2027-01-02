#ifndef ENGINE_H
#define ENGINE_H

#include "backend.h"
#include "image.h"
#include "animation.h"
#include "graphics.h"
#include "vec3.h"
#include "forms.h"
#include "object.h"
#include "objects_list.h"
#include "collision.h"
#include "map.h"
#include "audio/synth.h"

void set_map_size(int width, int height);
void set_current_map(map_t *map);
map_t *get_current_map();
void set_onchange_map(void (*func)());
void set_player_object(object_t *obj);
void engine_run();

/// ширина каждой карты в тайлах
extern int map_width;
/// высота каждой карты в тайлах
extern int map_height;

#endif // !ENGINE_H
