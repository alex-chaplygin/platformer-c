#include "generator.h"

/**
 * @brief Создает первый уровень игры
 * @param map Указатель на карту
 * @param width Ширина карты
 * @param height Высота карты
 */
void room_1_1(int **map, int width, int height) 
{
    int tiles[] = {TILE_WALL, TILE_HALF_WALL};
    map_fill_tiles(map, width, height, 0, 0, width, height, TILE_EMPTY);
    map_fill_tiles(map, width, height, 0, 0, width, 4, TILE_WALL);
    map_fill_chessorder(map, width, height, 0, 4, width, 1, tiles, 2);
    map_fill_tiles(map, width, height, 0, height - 10, 1, 10, TILE_WALL);
    map_fill_tiles(map, width, height, width - 1, height - 10, 1, 10, TILE_WALL);
    map_fill_tiles(map, width, height, 1,  height - 2, 18, 2, TILE_WALL);
    map_fill_tiles(map, width, height, 5,  height - 3, 14, 1, TILE_WALL);
    map_fill_tiles(map, width, height, 12, height - 5, 7,  2, TILE_WALL);
    map_fill_tiles(map, width, height, 14, height - 7, 5,  2, TILE_WALL);
    map_fill_tiles(map, width, height, 22, height - 2, 17, 2, TILE_WALL);
    map_fill_tiles(map, width, height, 22, height - 3, 13, 1, TILE_WALL);
    map_fill_tiles(map, width, height, 22, height - 5, 7,  2, TILE_WALL);
    map_fill_tiles(map, width, height, 22, height - 7, 5,  2, TILE_WALL);
    map_fill_tiles(map, width, height, 19, height - 7, 1, 1, TILE_HALF_WALL);
    map_fill_tiles(map, width, height, 21, height - 7, 1, 1, TILE_HALF_WALL);
    build_rope(map, width, height, 20, height - 7, 7);
    build_platform(map, width, height, 3, height - 5, 9);
    build_spikes(map, width, height, 29, height - 5, 8);
    build_door(map, width, height, 1, 0, height - 2);
    build_door(map, width, height, width - 2, 0, height - 2);
}
