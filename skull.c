#include <stdio.h>
#include "engine/engine.h"
#include "mont.h"
#include "generator.h"
#include "skull.h"

/**
 * @brief Внутренняя функция создания анимации черепа с выбором направления.
 * @param reverse 0 - по часовой (вправо), 1 - против часовой (влево).
 * @return Указатель на созданную анимацию или NULL при ошибке загрузки кадров.
 */
static animation_t *load_skull_animation(int reverse)
{
    image_t *frames[8];
    char path[64];

    for (int i = 0; i < 8; i++) {
        int idx = reverse ? (8 - i) % 8 : i;
        snprintf(path, sizeof(path), "images/skull/skull_%d.png", idx);
        frames[i] = load_image(path);
        if (!frames[i])
            return NULL;
    }

    return create_animation(frames, 8, 6, 1);
}

/**
 * Горизонтальное движение черепа
 *
 * @param obj череп
 */
void skull_horiz_move(object_t *obj)
{
    map_t *map = get_current_map();
    if (map == NULL || obj->v.x == 0)
        return;

    image_t *im = animation_image(obj->state->animation);
    int x = obj->pos.x;
    int y = obj->pos.y;
    int vx = obj->v.x;
    int w = image_width(im);
    int h = image_height(im);
    // край черепа по ходу движения
    int pos_x = (vx < 0) ? x : x + w - 1;
    // тайл по ходу движения
    int tile_ahead = get_map_vector_tile(map, pos_x, y, vx, 0);
    // тайл внизу по ходу движения
    int tile_ahead_under = get_map_vector_tile(map, pos_x, y, vx, h + TILE_SIZE/2);
    if (tile_ahead != TILE_EMPTY && tile_ahead != TILE_LADDER_LEFT && tile_ahead != TILE_LADDER_RIGHT
	&& tile_ahead != TILE_LASER_1 && tile_ahead != TILE_LASER_2
	|| tile_ahead_under == TILE_EMPTY) {
        obj->v.x = -obj->v.x;
        object_set_state(obj, obj->v.x > 0 ? SKULL_RIGHT : SKULL_LEFT);
    }
}

/** 
 * инициализация всех состояний черепов
 */
void init_skulls()
{
    image_t* stand_frames[1] = { load_image("images/skull/skull_0.png") };
    
    register_state(SKULL_LEFT, load_skull_animation(1), NULL, NULL, skull_horiz_move);
    register_state(SKULL_RIGHT, load_skull_animation(0), NULL, NULL, skull_horiz_move);
    register_state(SKULL_STAND, create_animation(stand_frames, 1, 6, 1), NULL, NULL, NULL);    
}

// создать череп, tx, ty - координаты в тайлах верхнего левого тайла (сделать общий макрос)
// dir - направление, 1 - вправо, -1 - влево
void create_slow_skull(map_t *m, int tx, int ty, int dir)
{
    int s = (dir > 0) ? SKULL_RIGHT : SKULL_LEFT;
    object_t *o = create_object(SKULL_ID, vec3_create(tx * TILE_SIZE, ty * TILE_SIZE, 2), s);
    set_velocity(o, vec3_create(dir * SKULL_SPEED, 0, 0));
    map_add_object(m, o);
}

void create_fast_skull(map_t *m, int tx, int ty, int dir)
{
    create_slow_skull(m, tx, ty, dir * 2);
}

// создать прыгающий череп, tx, ty - координаты в тайлах верхнего левого тайла (сделать общий макрос)
// dir - направление начального движения, 1 - вправо, -1 - влево
void create_slow_jump_skull(map_t *m, int tx, int ty, int dir)
{
    create_slow_skull(m, tx, ty, dir);
}

void create_fast_jump_skull(map_t *m, int tx, int ty, int dir)
{
    create_slow_skull(m, tx, ty, dir * 2);
}
