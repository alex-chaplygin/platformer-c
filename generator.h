#define TILE_EMPTY 0
#define TILE_WALL 1
#define TILE_HALF_WALL 2
#define TILE_PLATFORM 3
#define TILE_ROPE_START 4
#define TILE_ROPE 5
#define TILE_BLUE_DOOR 6
#define TILE_TRACK_START 7
#define TILE_TRACK 8
#define TILE_TRACK_END 9
#define TILE_LADDER_LEFT 10
#define TILE_LADDER_RIGHT 11
#define TILE_COL_LEFT 12
#define TILE_COL_RIGHT 13
#define TILE_FIRE_1 14
#define TILE_FIRE_2 15
#define SCREEN_ROWS 25
#define SCREEN_COLS 40 

void map_fill_tiles(int **map, int x, int y, int fill_width, int fill_height, int tile);
void map_fill_chessorder(int **map,
                         int x, int y, int fill_width, int fill_height,
                         int *tiles, int tile_count);
void build_platform(int **map, int x, int y, int length);
void build_rope(int **map, int x, int y, int length);
void build_track(int **map, int x, int y, int length);
void build_door(int **map, int x, int y, int length);
void build_stairs(int **map, int x, int y, int length);
