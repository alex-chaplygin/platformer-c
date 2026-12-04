#include "generator.h"

/**
 * @brief Создает первый уровень игры
 * @param map Указатель на карту
 * @param width Ширина карты
 * @param height Высота карты
 */
void room_1_1(int **map) 
{
    int tiles[] = {TILE_WALL, TILE_HALF_WALL};
    map_fill_tiles(map, 0, 0, SCREEN_COLS, SCREEN_ROWS, TILE_EMPTY);
    map_fill_tiles(map, 0, 0, SCREEN_COLS, 4, TILE_WALL);
    map_fill_chessorder(map, 0, 4, SCREEN_COLS, 1, tiles, 2);
    map_fill_tiles(map, 0, SCREEN_ROWS - 10, 1, 10, TILE_WALL);
    map_fill_tiles(map, SCREEN_COLS - 1, SCREEN_ROWS - 10, 1, 10, TILE_WALL);
    map_fill_tiles(map, 1,  SCREEN_ROWS - 2, 18, 2, TILE_WALL);
    map_fill_tiles(map, 5,  SCREEN_ROWS - 3, 14, 1, TILE_WALL);
    map_fill_tiles(map, 12, SCREEN_ROWS - 5, 7,  2, TILE_WALL);
    map_fill_tiles(map, 14, SCREEN_ROWS - 7, 5,  2, TILE_WALL);
    map_fill_tiles(map, 22, SCREEN_ROWS - 2, 17, 2, TILE_WALL);
    map_fill_tiles(map, 22, SCREEN_ROWS - 3, 13, 1, TILE_WALL);
    map_fill_tiles(map, 22, SCREEN_ROWS - 5, 7,  2, TILE_WALL);
    map_fill_tiles(map, 22, SCREEN_ROWS - 7, 5,  2, TILE_WALL);
    map_fill_tiles(map, 19, SCREEN_ROWS - 7, 1, 1, TILE_HALF_WALL);
    map_fill_tiles(map, 21, SCREEN_ROWS - 7, 1, 1, TILE_HALF_WALL);
    build_rope(map, 20, SCREEN_ROWS - 7, 7);
    build_platform(map, 3, SCREEN_ROWS - 5, 9);
    build_track(map, 29, SCREEN_ROWS - 5, 8);
    build_door(map, 1, 0, SCREEN_ROWS - 2);
    build_door(map, SCREEN_COLS - 2, 0, SCREEN_ROWS - 2);
}
