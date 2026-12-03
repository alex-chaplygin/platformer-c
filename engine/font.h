#ifndef FONT_H
#define FONT_H

#include "backend.h"

typedef struct {
    image_t *font_map;
    int char_w; // ширина символа
    int char_h; // высота символа
    char offset; // сдвиг (индекс первого символа шрифта по ASCII)
    int kern; // расстояние между символами
    int cols; // Количество символов в строке картинки-атласа
} font_t;

font_t *make_font(char *font_file, int char_w, int char_h, char offset, int kern);

void show_text(font_t *font, char *str, int x, int y);

#endif // FONT_H
