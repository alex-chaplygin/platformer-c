/**
 * @file engine.h
 * @brief Главный модуль движка: мир из комнат, три системы координат.
 *
 * Системы координат:
 * - мировая: float, пиксели, (0, 0) - левый верхний угол матрицы комнат;
 * - комнатная: float, пиксели внутри комнаты, (0, 0) - левый верхний угол комнаты;
 * - экранная: int, пиксели окна, (0, 0) - левый верхний угол окна.
 *
 * Размер карты задается в тайлах, размер тайла - TILE_SIZE пикселей.
 */

#ifndef ENGINE_H
#define ENGINE_H

void world_init(int rows, int cols);
void set_map_size(int width, int height);
void set_map(map_t *map, int row, int col);
map_t *get_map(int row, int col);
void add_object(object_t *obj);
void remove_object(object_t *obj);
void set_input_func(void (*func)());
void engine_run();

#endif // !ENGINE_H
