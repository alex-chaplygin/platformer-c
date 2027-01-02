#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../engine.h"
#include "../../generator.h"

int map[SCREEN_ROWS * SCREEN_COLS];

void map_set_tile(int *map, int row, int col, int tile)
{
    map[row * SCREEN_COLS + col] = tile;
}

void map_fill_tiles(int *map, int x, int y, int fill_width, int fill_height, int tile) 
{
    for (int row = y; row < y + fill_height; row++)
        for (int col = x; col < x + fill_width; col++)
            if (row >= 0 && row < SCREEN_ROWS && col >= 0 && col < SCREEN_COLS)
                map_set_tile(map, row, col, tile);
}

void init_objects()
{
    image_t *image = load_image("../../images/skull/skull_0.png");
    animation_t *anim = create_animation(&image, 1, 1, 0);
    int r[] = {0, 0, 64, 56};
    form_t f = create_form(r, 1);
    register_state(1, anim, &f, NULL, NULL);    
}

/** 
 * Тестовая карта
 */
map_t *test_map()
{
    map_fill_tiles(map, 0, 0, SCREEN_COLS, SCREEN_ROWS, TILE_WALL);
    map_fill_tiles(map, 0, 5, SCREEN_COLS - 17, 4, TILE_EMPTY);
    map_set_tile(map, 7, 20, TILE_DOOR);
    return create_map(map);
}

/** 
 * Функция столкновения. Удалит объект.
 *
 * @param obj 
 * @param tile_x 
 * @param tile_y 
 * @param tile_type 
 */
void tile_collision(object_t *obj, map_t *map, int tile_x, int tile_y, int tile_type)
{
    printf("tile collision\n");
    if (tile_type == TILE_DOOR) {
	map_remove_object(map, obj);
	set_player_object(NULL);
    }
}

int main(int argc, char *argv[]) 
{
    create_window(800, 600, "Platformer's engine");
    set_map_size(SCREEN_COLS, SCREEN_ROWS);
    set_tiles(32, 32, "../../images/atlas1.png");
    init_objects();
    init_collisions(2);
    map_t *m = test_map();
    object_t *s = create_object(1, vec3_create(0, 6 * 32, 0), 1);
    set_velocity(s, vec3_create(7, 0, 0));
    map_add_object(m, s);
    set_player_object(s);
    set_tile_collision_func(1, tile_collision);
    set_current_map(m);
    engine_run();
    destroy_window();
    return 0;
}
