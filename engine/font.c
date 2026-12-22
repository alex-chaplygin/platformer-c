#include "font.h"
#include <stdlib.h>


/**
 * @brief Cоздает струкутру шрифта
 * @param font_file Указатель на файл с символами шрифта.
 * @param char_w ширина символа.
 * @param char_h высота символа.
 * @param offset смещение (ASCII код первого символа в шрифте).
 * @param kern расстояние между символами при выводе теста.
 * @return структура font_t.
 */

font_t *make_font(char *font_file, int char_w, int char_h, char offset, int kern)
{
    if (!font_file || char_w <= 0 || char_h <= 0)
        return NULL;

    image_t* font_map = load_image(font_file);
    font_t *font = (font_t *)malloc(sizeof(font_t));
    if (!font)
        return NULL;

    font->font_map = font_map;
    font->char_w = char_w;
    font->char_h = char_h;
    font->offset = offset;
    font->kern = kern;
    font->cols = font_map->width / char_w;

    return font;
}

/**
 * @brief Выводит текст на экран
 * @param font Указатель на структуру шрифта.
 * @param *str текст для вывода.
 * @param x, y координаты, где должен находится выводимый текст.
 */

void show_text(font_t *font, char *str, int x, int y)
{
    if (!font || !font->font_map || !str)
        return;

    int cur_x = x;

    for (char *i = str; *i != '\0'; i++)
    {

        // Индекс символа в сетке (unsigned char не дает отрицательные значений)
        int index = (unsigned char)(*i) - (unsigned char)font->offset;
        
        int part_x = (index % font->cols) * font->char_w;
        int part_y = (index / font->cols) * font->char_h;

        if (index < 0 || part_y >= font->font_map->height) 
            continue;

        draw_part_image(font->font_map, part_x, part_y, font->char_w, font->char_h, cur_x, y);

        cur_x += font->char_w + font->kern;
    }
}


