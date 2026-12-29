#ifndef GRAPHICS_H
#define GRAPHICS_H

#include "font.h"

enum {
    /// Одиночное изображение
    SPRITE,
    /// Анимация
    ANIMATION,
    /// Текст
    TEXT
};

typedef struct sprite_t
{
    int type; // тип спрайта
    union {
	    image_t *im; // указатель на изображение спрайта
	    animation_t *anim; // указатель на анимацию
        struct {
            font_t *font; // указатель на шрифт
            char *text;   // текст для вывода
        };
    };
    int x; // координата x спрайта
    int y; // координата y спрайта             
    int z; // координата z спрайта для определения порядка отрисовки
    struct sprite_t *prev; // указатель на предыдущий спрайт в списке
    struct sprite_t *next; // указатель на следующий спрайт в списке
} sprite_t;

sprite_t *add_sprite(image_t *im, int x, int y, int z);
sprite_t *add_animation(animation_t *a, int x, int y, int z);
sprite_t *add_text_sprite(font_t *f, char *text, int x, int y, int z);
void set_text(sprite_t *s, char *text);
void set_tiles(int w, int h, char *file_name);
void set_screen(int *screen, int cols, int rows);
void set_screen1(int *screen);
void set_screen2(int *screen);
void set_screen3(int *screen);
void set_scroll(int ofs_x, int ofs_y);
void draw_screen();
void move_sprite(sprite_t *s, int x, int y);
void remove_sprite(sprite_t *s);
void clear_sprites(int z);
void show_background();
void hide_background();
void show_sprites();
void hide_sprites();
void clear_screen();

extern int tile_width;
extern int tile_height;

#endif
