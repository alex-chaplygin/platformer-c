#include <stdio.h>
#include <assert.h>

#include "engine/engine.h"
#include "mont.h"
#include "generator.h"
#include "player.h"

int tile_width = 32;
int tile_height = 32;

image_t *load_image(char *path)
{
    static image_t img;
    return &img;
}

animation_t *create_animation(
    image_t **frames,
    int count,
    int speed,
    int looping)
{
    static animation_t anim;
    return &anim;
}

void register_state(int id, animation_t *anim,
                    action_f first, action_f update)
{
}

int get_map_tile(map_t *map, int x, int y)
{
    if (x < 0 || y < 0)
        return TILE_EMPTY;

    int col = x / tile_width;
    int row = y / tile_height;

    if (col >= map->width || row >= map->height)
        return TILE_EMPTY;

    return map->tiles[row * map->width + col];
}

int get_map_vector_tile(map_t *map, int x, int y, int vx, int vy)
{
    return get_map_tile(map, x + vx, y + vy);
}

void object_set_state(object_t *obj, int state)
{
    obj->current_state = state;
}

void test_player_column()
{
    int tiles[] = {
        TILE_ROPE_START,
        TILE_ROPE,
        TILE_ROPE,
        TILE_EMPTY
    };

    map_t map = {0};

    map.width = 1;
    map.height = 4;
    map.tiles = tiles;

    object_t player = {0};

    player.map = &map;
    player.current_state = PLAYER_ROPE;

    player.pos.x = 16;
    player.pos.y = 32;

    player.v.y = 1;

    int i = 0;

    while (player.current_state == PLAYER_ROPE && i < 100) {

        player_column(&player);

        if (player.current_state == PLAYER_ROPE)
            player.pos.y += player.v.y;

        i++;
    }

    assert(player.current_state == PLAYER_STAND_RIGHT);
    assert(player.v.y == 0);

    printf("Тест пройден!\n");
}

int main()
{
    test_player_column();

    return 0;
}
