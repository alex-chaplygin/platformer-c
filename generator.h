#define TILE_EMPTY 0
#define TILE_WALL 1
#define TILE_HALF_WALL 2
#define TILE_PLATFORM 3
#define TILE_ROPE_START 4
#define TILE_ROPE 5
#define TILE_BLUE_DOOR 6
#define TILE_SPIKE_START 7
#define TILE_SPIKE 8
#define TILE_SPIKE_END 9

void map_fill_tiles(int **map, int width, int height, int x, int y, int fill_width, int fill_height, int tile);
void map_fill_chessorder(int **map, int width, int height,
                         int x, int y, int fill_width, int fill_height,
                         int *tiles, int tile_count);
void build_platform(int **map, int width, int height, int x, int y, int length);
void build_rope(int **map, int width, int height, int x, int y, int length);
void build_spikes(int **map, int width, int height, int x, int y, int length);
void build_door(int **map, int width, int height, int x, int y, int length);
void create_level_1(int **map, int width, int height);