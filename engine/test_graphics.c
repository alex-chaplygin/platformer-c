#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "backend.h"
#include "image.h"
#include "animation.h"
#include "font.h"
#include "graphics.h"

static sprite_t *text_spr = NULL;
static int score = 47750;

void on_key_down(char key)
{
    char buf[32];
    if (key >= '0' && key <= '9') {
        score = score * 10 + (key - '0');
        if (score > 999999)
            score = key - '0';
        sprintf(buf, "%d", score);
        set_text(text_spr, buf);
    } else if (key == 'c' || key == 'C') {
        score = 0;
        set_text(text_spr, "0");
    } else if (key == '1') {
        set_text(text_spr, "100");
    }
}

int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;

    create_window(800, 600);
    set_fps(60);
    set_key_down(on_key_down);

    int **screen = malloc(25 * sizeof(int*));
    for (int y = 0; y < 25; y++) {
        screen[y] = calloc(40, sizeof(int));
    }
    set_screen(screen, 40, 25);

    set_tiles(32, 32, "../images/atlas1.png");

    image_t *font_check = load_image("../images/font.png");
    int char_w = font_check ? image_width(font_check) / 10 : 16;
    int char_h = font_check ? image_height(font_check) : 16;
    font_t *digit_font = make_font("../images/font.png", char_w, char_h, '0', 2);

    image_t *static_im = load_image("../images/font.png");
    sprite_t *spr_static = add_sprite(static_im, 50, 100, 1);

    image_t *frames[2];
    frames[0] = load_image("../images/atlas1.png");
    frames[1] = load_image("../images/atlas2.png");
    animation_t *img_anim = create_animation(frames, 2, 30, 1);
    sprite_t *spr_img_anim = add_animation(img_anim, 50, 200, 2);

    int tile_frames[] = { 0, 1, 2, 3 };
    animation_t *tile_anim = create_tile_animation(tile_frames, 2, 1, 2, 20, 1);
    sprite_t *spr_tile_anim = add_animation(tile_anim, 15, 10, 3);

    text_spr = add_text_sprite(digit_font, "47750", 300, 50, 10);

    // printf("Интеграционный тест запущен:\n");
    // printf("Нажимайте цифры 0-9 для изменения текста, 'c' для сброса в 0.\n");

    while (!is_quit()) {
        draw_screen();
        update_window();
    }

    remove_sprite(text_spr);
    remove_sprite(spr_tile_anim);
    remove_sprite(spr_img_anim);
    remove_sprite(spr_static);
    destroy_animation(tile_anim);
    destroy_animation(img_anim);
    for (int y = 0; y < 25; y++) free(screen[y]);
    free(screen);
    destroy_window();
    return 0;
}
