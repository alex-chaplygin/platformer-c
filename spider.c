#include <stdio.h>
#include "engine/engine.h"
#include "spider.h"
#include "mont.h"

/** 
 * Создать анимацию паука
 *
 * @return анимация
 */
animation_t *spider_animation()
{
    image_t *frames[2];
    char path[64];

    for (int i = 0; i < 2; i++) {
        snprintf(path, sizeof(path), "images/spider/spider_%d.png", i);
        frames[i] = load_image(path);
        if (!frames[i])
            return NULL;
    }
    return create_animation(frames, 2, 6, 1);
}

/** 
 * Инициализация состояний паука
 */
void init_spider()
{
    animation_t *a = spider_animation();
    register_state(SPIDER_HORIZ, a, NULL, NULL, NULL);
    register_state(SPIDER_VERT, a, NULL, NULL, NULL);
}

// создать паука, tx, ty - координаты в тайлах верхнего левого тайла (сделать общий макрос)
// dir - направление, 1 - вправо, -1 - влево
void create_slow_spider(map_t *m, int tx, int ty, int dir)
{
    int s = SPIDER_HORIZ;
    object_t *o = create_object(SPIDER_ID, vec3_create(tx * TILE_SIZE, ty * TILE_SIZE, 1), s);
    set_velocity(o, vec3_create(dir * SPIDER_SPEED, 0, 0));
    map_add_object(m, o);
}

void create_fast_spider(map_t *m, int tx, int ty, int dir)
{
    create_slow_spider(m, tx, ty, dir * 2);
}
