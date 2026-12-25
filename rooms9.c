#include "engine/engine.h"
#include "rooms.h"
#include "generator.h"

map_t *room_9_1(int *map)
{
    int fire[] = { TILE_FIRE_4, TILE_FIRE_3, TILE_FIRE_1, TILE_FIRE_2 };
    int lava1[] = { TILE_LAVA_BRICK_2, TILE_LAVA, TILE_LAVA_BRICK_3, TILE_LAVA, TILE_LAVA_BRICK_1 };
    int lava2[] = { TILE_LAVA_BRICK_1, TILE_LAVA_BRICK_2, TILE_LAVA, TILE_LAVA_BRICK_3, TILE_LAVA };
    int lava3[] = { TILE_LAVA_BRICK_3, TILE_LAVA, TILE_LAVA_BRICK_1, TILE_LAVA_BRICK_2, TILE_LAVA };
    int lava4[] = { TILE_LAVA, TILE_LAVA_BRICK_3, TILE_LAVA, TILE_LAVA_BRICK_1, TILE_LAVA_BRICK_2 };
    int lava5[] = { TILE_LAVA, TILE_LAVA_BRICK_1, TILE_LAVA_BRICK_2, TILE_LAVA, TILE_LAVA_BRICK_3 };

    map_free(room_5_4(map));
    map_fill_tiles(map, 0, 4, 2, 5, TILE_WALL);
    map_fill_tiles(map, 8, 9, 24, 1, TILE_BRIDGE);
    map_fill_chessorder(map, 5, 12, 30, 1, fire, 4);
    map_fill_chessorder(map, 5, 13, 30, 1, lava1, 5);
    map_fill_chessorder(map, 5, 14, 13, 1, lava1, 5);
    map_fill_chessorder(map, 24, 14, 11, 1, lava2, 5);
    map_fill_chessorder(map, 6, 15, 14, 1, lava3, 5);
    map_fill_chessorder(map, 21, 15, 13, 1, lava3, 5);
    map_fill_chessorder(map, 7, 16, 5, 1, lava2, 5);
    map_fill_chessorder(map, 15, 16, 10, 1, lava3, 5);
    map_fill_chessorder(map, 27, 16, 6, 1, lava2, 5);
    map_fill_chessorder(map, 8, 17, 24, 1, lava4, 5);
    map_fill_chessorder(map, 10, 18, 4, 1, lava4, 5);
    map_fill_chessorder(map, 17, 18, 6, 1, lava5, 5);
    map_fill_chessorder(map, 25, 18, 4, 1, lava4, 5);
    map_fill_chessorder(map, 13, 19, 12, 1, lava5, 5);
    map_fill_tiles(map, 16, 20, 1, 1, TILE_LAVA_BRICK_3);
    map_fill_chessorder(map, 18, 20, 4, 1, lava2, 5);
    map_fill_tiles(map, 23, 20, 1, 1, TILE_LAVA_BRICK_1);
    map_fill_tiles(map, 20, 21, 1, 1, TILE_LAVA);
    map_fill_tiles(map, 21, 21, 1, 1, TILE_LAVA_BRICK_1);
    map_t *m = create_map(map);
    return m;
}

map_t *room_9_2(int *map)
{
    int fire[] = { TILE_FIRE_2, TILE_FIRE_1, TILE_FIRE_4, TILE_FIRE_3 };
    int lava[] = { TILE_LAVA, TILE_LAVA_BRICK_1, TILE_LAVA_BRICK_2,
                   TILE_LAVA_BRICK_1, TILE_LAVA_BRICK_3 };


    map_free(room_5_8(map));
    map_fill_tiles(map, 1, 10, 1, 1, TILE_EMPTY);
    map_fill_tiles(map, 38, 10, 1, 1, TILE_EMPTY);
    map_fill_tiles(map, 1, 15, 1, 1, TILE_EMPTY);
    map_fill_tiles(map, 38, 15, 1, 1, TILE_EMPTY);
    map_fill_tiles(map, 23, 14, 2, 1, TILE_EMPTY);
    map_fill_tiles(map, 17, 21, 1, 1, TILE_FIRE_3);
    map_fill_tiles(map, 22, 21, 1, 1, TILE_WALL);
    map_fill_tiles(map, 0, 4, 1, 1, TILE_WALL);
    map_fill_tiles(map, 39, 4, 1, 5, TILE_WALL);
    map_fill_tiles(map, 2, 14, 15, 1, TILE_HALF_WALL);
    map_fill_tiles(map, 25, 14, 13, 1, TILE_HALF_WALL);
    build_rope(map, 21, 11, 7);
    map_fill_chessorder(map, 2, 21, 16, 1, fire, 4);
    map_fill_chessorder(map, 23, 21, 15, 1, fire, 4);
    map_fill_chessorder(map, 3, 22, 13, 1, lava, 5);
    map_fill_chessorder(map, 24, 22, 13, 1, lava, 5);
    map_fill_chessorder(map, 4, 23, 11, 1, lava, 5);
    map_fill_chessorder(map, 25, 23, 11, 1, lava, 5);
    map_t *m = create_map(map);
    return m;
}

map_t *room_9_3(int *map)
{
    int fire[] = { TILE_FIRE_1, TILE_FIRE_2, TILE_FIRE_3, TILE_FIRE_4 };
    int lava[] = { TILE_LAVA_BRICK_1, TILE_LAVA_BRICK_2, TILE_LAVA_BRICK_1,
                   TILE_LAVA, TILE_LAVA_BRICK_3 };


    map_free(room_5_7(map));
    map_fill_tiles(map, 18, 3, 1, 1, TILE_EMPTY);
    map_fill_tiles(map, 21, 3, 1, 1, TILE_EMPTY);
    build_door(map, 7, 5, 13);
    map_fill_tiles(map, 23, 5, 1, 5, TILE_WALL);
    map_fill_tiles(map, 5, 10, 1, 1, TILE_COL_RIGHT);
    map_fill_tiles(map, 4, 11, 1, 1, TILE_COL_RIGHT);
    map_fill_tiles(map, 19, 14, 1, 1, TILE_COL_RIGHT);
    map_fill_tiles(map, 9, 15, 3, 1, TILE_BRIDGE);
    build_rope(map, 32, 9, 11);
    build_rope(map, 35, 9, 10);

    map_fill_tiles(map, 3, 19, 1, 1, TILE_FIRE_4);
    map_fill_chessorder(map, 4, 19, 2, 1, fire, 2);
    map_fill_chessorder(map, 15, 19, 2, 1, fire, 2);
    map_fill_tiles(map, 3, 20, 1, 2, TILE_LAVA_BRICK_2);
    map_fill_tiles(map, 4, 20, 1, 2, TILE_LAVA_BRICK_1);
    map_fill_tiles(map, 5, 20, 1, 2, TILE_LAVA);
    map_fill_tiles(map, 15, 20, 1, 3, TILE_LAVA_BRICK_1);
    map_fill_tiles(map, 16, 20, 1, 3, TILE_LAVA);
    map_fill_chessorder(map, 23, 22, 14, 1, fire, 4);
    map_fill_chessorder(map, 23, 23, 14, 1, lava, 5);
    map_t *m = create_map(map);
    return m;
}

map_t *room_9_4(int *map)
{
    int tiles[] = { TILE_WALL, TILE_HALF_WALL };
    int fire[] = { TILE_FIRE_2, TILE_FIRE_4 };
    int lava[] = { TILE_LAVA_BRICK_3, TILE_LAVA_BRICK_1, TILE_LAVA_BRICK_3,
                   TILE_LAVA_BRICK_2, TILE_LAVA };


    map_free(room_3_2(map));
    map_fill_tiles(map, 18, 0, 3, 4, TILE_WALL);
    map_fill_chessorder(map, 18, 4, 3, 1, tiles, 2);
    map_fill_tiles(map, 18, 5, 3, 4, TILE_EMPTY);
    build_stairs(map, 19, 0, 9);
    map_fill_tiles(map, 17, 9, 1, 1, TILE_EMPTY);
    map_fill_tiles(map, 20, 9, 1, 1, TILE_HALF_WALL);

    map_fill_tiles(map, 1, 10, 3, 4, TILE_PLATFORM_3);
    map_fill_tiles(map, 1, 15, 3, 4, TILE_PLATFORM_3);
    map_fill_tiles(map, 2, 20, 1, 4, TILE_PLATFORM_3);
    map_fill_tiles(map, 5, 9, 2, 1, TILE_PLATFORM_3);
    map_fill_tiles(map, 8, 9, 2, 1, TILE_PLATFORM_3);
    map_fill_tiles(map, 11, 9, 2, 1, TILE_PLATFORM_3);

    for (int x = 8; x <= 11; x += 3) {
        map_fill_chessorder(map, x, 16, 2, 1, fire, 2);
        map_fill_tiles(map, x, 17, 1, 2, TILE_LAVA_BRICK_3);
        map_fill_tiles(map, x + 1, 17, 1, 2, TILE_LAVA_BRICK_2);
    }

    for (int x = 14; x <= 24; x += 5) {
        map_fill_tiles(map, x, 11, 2, 1, TILE_FIRE_2);
        map_fill_tiles(map, x + 2, 11, 1, 1, TILE_FIRE_4);
        map_fill_chessorder(map, x, 12, 3, 1, lava, 3);
    }
    map_fill_chessorder(map, 17, 12, 2, 1, fire, 2);
    map_fill_chessorder(map, 22, 12, 2, 1, fire, 2);
    map_fill_tiles(map, 27, 12, 1, 1, TILE_FIRE_4);
    map_fill_chessorder(map, 14, 13, 14, 1, lava, 5);
    map_fill_tiles(map, 28, 13, 1, 1, TILE_FIRE_4);
    map_fill_tiles(map, 28, 12, 1, 1, TILE_EMPTY);
    map_fill_tiles(map, 18, 15, 1, 1, TILE_EMPTY);
    map_fill_tiles(map, 27, 15, 1, 4, TILE_EMPTY);
    map_fill_tiles(map, 15, 19, 1, 1, TILE_WALL);
    map_fill_tiles(map, 20, 19, 1, 1, TILE_TRACK_START_3);
    map_fill_tiles(map, 21, 19, 2, 1, TILE_TRACK_3);
    map_fill_tiles(map, 23, 19, 3, 1, TILE_WALL);
    map_fill_tiles(map, 26, 19, 3, 1, TILE_TRACK_3);
    map_fill_tiles(map, 29, 19, 1, 1, TILE_TRACK_END_3);
    map_fill_chessorder(map, 5, 23, 2, 1, fire, 2);
    map_t *m = create_map(map);
    return m;
}

map_t *room_9_5(int *map)
{
    int left_fire[] = { TILE_FIRE_4, TILE_FIRE_1, TILE_FIRE_2, TILE_FIRE_3 };
    int right_fire[] = { TILE_FIRE_3, TILE_FIRE_4, TILE_FIRE_1, TILE_FIRE_2 };
    int lava_top[] = { TILE_LAVA_BRICK_2, TILE_LAVA_BRICK_1, TILE_LAVA,
                       TILE_LAVA_BRICK_3, TILE_LAVA_BRICK_1 };
    int lava_bottom[] = { TILE_LAVA, TILE_LAVA_BRICK_3, TILE_LAVA_BRICK_1,
                          TILE_LAVA_BRICK_2, TILE_LAVA_BRICK_1 };


    map_free(room_5_8(map));
    map_fill_tiles(map, 1, 10, 1, 1, TILE_EMPTY);
    map_fill_tiles(map, 38, 10, 1, 1, TILE_EMPTY);
    map_fill_tiles(map, 1, 15, 1, 1, TILE_EMPTY);
    map_fill_tiles(map, 38, 15, 1, 1, TILE_EMPTY);
    map_fill_tiles(map, 2, 14, 13, 1, TILE_HALF_WALL);
    map_fill_tiles(map, 23, 14, 15, 1, TILE_HALF_WALL);
    build_rope(map, 18, 11, 7);
    map_fill_chessorder(map, 2, 21, 15, 1, left_fire, 4);
    map_fill_chessorder(map, 22, 21, 16, 1, right_fire, 4);
    map_fill_chessorder(map, 3, 22, 13, 1, lava_top, 5);
    map_fill_chessorder(map, 24, 22, 13, 1, lava_top, 5);
    map_fill_chessorder(map, 4, 23, 11, 1, lava_bottom, 5);
    map_fill_chessorder(map, 25, 23, 11, 1, lava_bottom, 5);
    map_t *m = create_map(map);
    return m;
}

map_t *room_9_6(int *map)
{
    return room_4_2(map);
}

map_t *room_9_7(int *map)
{
    return room_3_3(map);
}

map_t *room_9_8(int *map)
{
    int fire[] = { TILE_FIRE_2, TILE_FIRE_4, TILE_FIRE_3, TILE_FIRE_1 };
    int lava[] = { TILE_LAVA_BRICK_1, TILE_LAVA_BRICK_2, TILE_LAVA,
                   TILE_LAVA_BRICK_3, TILE_LAVA };


    map_free(room_2_2(map));
    build_stairs(map, 19, 0, 6);
    map_fill_tiles(map, 4, 5, 1, 4, TILE_EMPTY);
    map_fill_tiles(map, 36, 5, 1, 4, TILE_EMPTY);

    map_fill_chessorder(map, 15, 22, 11, 1, fire, 4);
    map_fill_chessorder(map, 13, 23, 2, 1, fire, 2);
    map_fill_chessorder(map, 15, 23, 11, 1, lava, 5);
    map_fill_tiles(map, 26, 23, 1, 1, TILE_FIRE_4);
    map_fill_tiles(map, 27, 23, 1, 1, TILE_FIRE_3);
    map_t *m = create_map(map);
    return m;
}

map_t *room_9_9(int *map)
{
    map_free(room_4_3(map));
    map_fill_tiles(map, 1, 4, 1, 1, TILE_WALL);
    map_fill_tiles(map, 39, 4, 1, 1, TILE_WALL);
    map_fill_tiles(map, 2, 5, 1, 4, TILE_WALL);
    map_t *m = create_map(map);
    return m;
}

map_t *room_9_10(int *map)
{
    int tiles[] = { TILE_WALL, TILE_HALF_WALL };
    int left_fire[] = { TILE_FIRE_4, TILE_FIRE_3, TILE_FIRE_1, TILE_FIRE_2 };
    int right_fire[] = { TILE_FIRE_2, TILE_FIRE_4, TILE_FIRE_3, TILE_FIRE_1 };
    int left_lava[] = { TILE_LAVA, TILE_LAVA_BRICK_3, TILE_LAVA,
                        TILE_LAVA_BRICK_1, TILE_LAVA_BRICK_2 };
    int right_lava[] = { TILE_LAVA_BRICK_2, TILE_LAVA, TILE_LAVA_BRICK_3,
                         TILE_LAVA, TILE_LAVA_BRICK_1 };

    map_fill_tiles(map, 0, 0, SCREEN_COLS, SCREEN_ROWS, TILE_EMPTY);
    map_fill_tiles(map, 0, 0, SCREEN_COLS, 4, TILE_WALL);
    map_fill_chessorder(map, 0, 4, SCREEN_COLS, 1, tiles, 2);
    build_stairs(map, 19, 0, 9);
    map_fill_tiles(map, 0, 9, 3, 5, TILE_WALL);
    map_fill_tiles(map, 18, 9, 4, 5, TILE_WALL);
    map_fill_tiles(map, 37, 9, 3, 5, TILE_WALL);
    map_fill_tiles(map, 3, 9, 15, 1, TILE_PLATFORM_2);
    map_fill_tiles(map, 22, 9, 15, 1, TILE_PLATFORM_2);
    map_fill_chessorder(map, 3, 11, 15, 1, left_fire, 4);
    map_fill_chessorder(map, 22, 11, 15, 1, right_fire, 4);
    for (int y = 12; y <= 13; y++) {
        map_fill_chessorder(map, 3, y, 15, 1, left_lava, 5);
        map_fill_chessorder(map, 22, y, 15, 1, right_lava, 5);
    }
    map_fill_tiles(map, 0, 14, SCREEN_COLS, SCREEN_ROWS - 14, TILE_WALL);
    map_t *m = create_map(map);
    return m;
}

map_t *room_9_11(int *map)
{
    return room_4_3(map);
}

map_t *room_9_12(int *map)
{
    return room_4_2(map);
}

map_t *room_9_13(int *map)
{
    map_free(room_6_10(map));
    map_fill_tiles(map, 14, 5, 1, 4, TILE_PURPLE_DOOR);
    map_fill_tiles(map, 24, 5, 1, 4, TILE_PURPLE_DOOR);
    map_fill_tiles(map, 2, 10, 1, 1, TILE_WALL);
    map_fill_tiles(map, 1, 11, 1, 1, TILE_WALL);
    map_fill_tiles(map, 35, 9, 1, 1, TILE_WALL);
    map_fill_tiles(map, 36, 10, 1, 1, TILE_WALL);
    map_fill_tiles(map, 37, 11, 1, 1, TILE_WALL);
    map_fill_tiles(map, 38, 12, 1, 1, TILE_WALL);
    map_fill_tiles(map, 15, 14, 4, 1, TILE_EMPTY);
    map_fill_tiles(map, 21, 14, 4, 1, TILE_EMPTY);
    map_fill_tiles(map, 2, 17, 4, 1, TILE_EMPTY);
    map_fill_tiles(map, 33, 17, 5, 1, TILE_EMPTY);
    map_fill_tiles(map, 11, 19, 1, 4, TILE_EMPTY);
    map_fill_tiles(map, 27, 19, 1, 4, TILE_EMPTY);
    map_fill_tiles(map, 19, 23, 2, 2, TILE_WALL);

    for (int x = 15; x <= 21; x += 6) {
        map_fill_tiles(map, x, 15, 1, 1, TILE_TRACK_START_4);
        map_fill_tiles(map, x + 1, 15, 2, 1, TILE_TRACK_4);
        map_fill_tiles(map, x + 3, 15, 1, 1, TILE_TRACK_END_4);
    }
    map_fill_tiles(map, 2, 18, 4, 1, TILE_BRIDGE);
    map_fill_tiles(map, 33, 18, 5, 1, TILE_BRIDGE);
    map_t *m = create_map(map);
    return m;
}

map_t *room_9_14(int *map)
{
    map_free(room_9_13(map));
    for (int x = 15; x <= 21; x += 6) {
        map_fill_tiles(map, x, 15, 1, 1, TILE_TRACK_START_3);
        map_fill_tiles(map, x + 1, 15, 2, 1, TILE_TRACK_3);
        map_fill_tiles(map, x + 3, 15, 1, 1, TILE_TRACK_END_3);
    }
    map_fill_tiles(map, 2, 18, 4, 1, TILE_PLATFORM_3);
    map_fill_tiles(map, 33, 18, 5, 1, TILE_PLATFORM_3);
    map_fill_tiles(map, 7, 18, 1, 1, TILE_WALL);
    map_fill_tiles(map, 31, 18, 1, 1, TILE_WALL);
    map_fill_tiles(map, 7, 19, 1, 4, TILE_BROWN_DOOR);
    map_fill_tiles(map, 31, 19, 1, 4, TILE_BROWN_DOOR);
    build_stairs(map, 19, 23, 2);
    map_t *m = create_map(map);
    return m;
}

map_t *room_9_15(int *map)
{
    return room_4_2(map);
}

map_t *room_9_16(int *map)
{
    return room_8_2(map);
}

map_t *room_9_17(int *map)
{
    return room_3_5(map);
}
