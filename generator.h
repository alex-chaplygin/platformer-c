enum {
    TILE_EMPTY,
    TILE_WALL,
    TILE_HALF_WALL,
    TILE_ROPE_START,
    TILE_ROPE,
    TILE_DOOR,
    TILE_TRACK_START,
    TILE_TRACK,
    TILE_TRACK_END,
    TILE_TRACK_START_2,
    TILE_TRACK_2,
    TILE_TRACK_END_2,
    TILE_TRACK_START_3,
    TILE_TRACK_3,
    TILE_TRACK_END_3,
    TILE_TRACK_START_4,
    TILE_TRACK_4,
    TILE_TRACK_END_4,
    TILE_PLATFORM,
    TILE_PLATFORM_2,
    TILE_PLATFORM_3,    
    TILE_PLATFORM_4,
    TILE_BLUE_DOOR,
    TILE_RED_DOOR,
    TILE_LADDER_LEFT,
    TILE_LADDER_RIGHT,
    TILE_LADDER_TOP_LEFT,   ///< Левая половина верхушки лестницы в кладке
    TILE_LADDER_TOP_RIGHT,  ///< Правая половина верхушки лестницы в кладке
    TILE_COL_RIGHT,
    TILE_COL_LEFT,
    TILE_FIRE_1,
    TILE_FIRE_2,
    TILE_FIRE_3,
    TILE_FIRE_4,
    TILE_LAVA_BRICK_1,
    TILE_LAVA_BRICK_2,
    TILE_LAVA,
    TILE_LAVA_BRICK_3,
    TILE_LASER_1,
    TILE_LASER_2,
};

#define SCREEN_ROWS 25
#define SCREEN_COLS 40 

void map_set_tile(int *map, int y, int x, int tile);
void map_fill_tiles(int *map, int x, int y, int fill_width, int fill_height, int tile);
void map_fill_chessorder(int *map,
                         int x, int y, int fill_width, int fill_height,
                         int *tiles, int tile_count);
void build_platform(int *map, int x, int y, int length);
void build_rope(int *map, int x, int y, int length);
void build_track(int *map, int x, int y, int length);
void build_column(int *map, int x, int y, int length);
void build_stairs(int *map, int x, int y, int length);
void fill_flames(int *map, int x, int y, int width, int phase);
void fill_lava(int *map, int x, int y, int width, int phase);
void map_mirror(int *map);

// создать череп, tx, ty - координаты в тайлах верхнего левого тайла (сделать общий макрос)
// dir - направление, 1 - вправо, -1 - влево
void create_slow_skull(map_t *m, int tx, int ty, int dir);
void create_fast_skull(map_t *m, int tx, int ty, int dir);

// создать прыгающий череп, tx, ty - координаты в тайлах верхнего левого тайла (сделать общий макрос)
// dir - направление начального движения, 1 - вправо, -1 - влево
void create_slow_jump_skull(map_t *m, int tx, int ty, int dir);
void create_fast_jump_skull(map_t *m, int tx, int ty, int dir);

// создать паука, tx, ty - координаты в тайлах верхнего левого тайла (сделать общий макрос)
// dir - направление, 1 - вправо, -1 - влево
void create_slow_spider(map_t *m, int tx, int ty, int dir);
void create_fast_spider(map_t *m, int tx, int ty, int dir);

// создать конвейер на карте tx, ty - координаты в тайлах левого тайла
void create_track(map_t *m, int tx, int ty, int length, int dir);

// создать исчезающую платформу tx, ty - координаты в тайлах левого тайла
void create_platform(map_t *m, int tx, int ty, int length);

// создать лазерные ворота, tx, ty - координаты в тайлах верхнего тайла
void create_laser_gate(map_t *m, int tx, int ty);

// создать двери, tx, ty - координаты в тайлах верхнего тайла (сделать общий макрос)
void create_blue_door(map_t *m, int tx, int ty);
void create_red_door(map_t *m, int tx, int ty);
void create_cyan_door(map_t *m, int tx, int ty);

void create_blue_key(map_t *m, int tx, int ty);
void create_red_key(map_t *m, int tx, int ty);
void create_cyan_key(map_t *m, int tx, int ty);
void create_torch(map_t *m, int tx, int ty);
void create_sword(map_t *m, int tx, int ty);
void create_amulet(map_t *m, int tx, int ty);
void create_jewel(map_t *m, int tx, int ty);
