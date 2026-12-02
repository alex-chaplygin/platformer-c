#include <stdio.h>
#include "engine/backend.h"
#include "engine/graphics.h"
#include "engine/animation.h"
#include "rooms.h"
#define TILE_SIZE 32 
#define SCREEN_ROWS 25
#define SCREEN_COLS 40 

/**
 * @brief Проверяет имеется ли в указанном расположении 
 * героя внутри спрайта стена
 * @param map указатель на массив карты
 * @param cols количество колонок
 * @param rows количество столбцов
 * @param x координата спрайта
 * @param y координата спрайта
 * @param w ширина спрайта
 * @param h высота спрайта
 * @return int 1 если в указанном месте стена, 0 если свободно
 */
int is_tile_under_sprite(int **map, int cols, int rows, int x, int y, int w, int h, int tile) 
{
    int left   = x / TILE_SIZE;
    int right  = (x + w - 1) / TILE_SIZE;
    int top    = y / TILE_SIZE;
    int bottom = (y + h - 1) / TILE_SIZE;
    for (int r = top; r <= bottom; r++) {
        for (int c = left; c <= right; c++) {
            if (r < 0 || r >= rows || c < 0 || c >= cols)
                return 1;
            if (map[r][c] == tile)
                return 1; 
        }
    }
    return 0;
}


int main(int argc, char *argv[]) 
{
    create_window(1280, 800);
    set_tiles(TILE_SIZE, TILE_SIZE, "images/atlas.png");
    int map[SCREEN_ROWS][SCREEN_COLS]; // двумерный массив для карты
    int *screen[SCREEN_ROWS]; // массив указателей на строки карты
    for (int row = 0; row < SCREEN_ROWS; row++) {
        screen[row] = map[row];
    }
   image_t* hero = load_image("images/Sprite_left.png");
    int hero_w = image_width(hero);
    int hero_h = image_height(hero);
    sprite_t* hero_sprite = add_sprite(hero, 150, 604, 1);
    room_1_1(screen, SCREEN_COLS, SCREEN_ROWS);
    set_screen(screen, SCREEN_COLS, SCREEN_ROWS);
    int speed = 5; // скорость перемещения влево вправо
    int up_speed = 7; // скорость прыжка наверх
    int down_speed = 7; // скорость падения
    int jump_timer = 0; // время прыжка
    while (!is_quit()) {
        int new_x = hero_sprite->x;
        int new_y = hero_sprite->y;
        int on_ground = is_tile_under_sprite(screen, SCREEN_COLS, SCREEN_ROWS, new_x, new_y + 1, hero_w, hero_h, 1);
        int on_ground2 = is_tile_under_sprite(screen, SCREEN_COLS, SCREEN_ROWS, new_x, new_y + 1, hero_w, hero_h, 2);
        int on_planform = is_tile_under_sprite(screen, SCREEN_COLS, SCREEN_ROWS, new_x, new_y + 1, hero_w, hero_h, 3);
        if (key_pressed("A"))
            if (!is_tile_under_sprite(screen, SCREEN_COLS, SCREEN_ROWS, new_x - speed, new_y, hero_w, hero_h, 1))
                new_x -= speed;
        if (key_pressed("D"))
            if (!is_tile_under_sprite(screen, SCREEN_COLS, SCREEN_ROWS, new_x + speed, new_y, hero_w, hero_h, 1))
                new_x += speed;
        if ((key_pressed("W")) && (on_ground || on_ground2))
            jump_timer = 15;
        if (jump_timer > 0) {
            if (!is_tile_under_sprite(screen, SCREEN_COLS, SCREEN_ROWS, new_x, new_y - up_speed, hero_w, hero_h, 1) && !is_tile_under_sprite(screen, SCREEN_COLS, SCREEN_ROWS, new_x, new_y - up_speed, hero_w, hero_h, 2)) {
                new_y -= up_speed;
                jump_timer--;
            } else
                jump_timer = 0;
            
        } else {
            if (!is_tile_under_sprite(screen, SCREEN_COLS, SCREEN_ROWS, new_x, new_y + down_speed, hero_w, hero_h, 1) && !is_tile_under_sprite(screen, SCREEN_COLS, SCREEN_ROWS, new_x, new_y + down_speed, hero_w, hero_h, 2))
                new_y += down_speed;
            else
                while (!is_tile_under_sprite(screen, SCREEN_COLS, SCREEN_ROWS, new_x, new_y + 1, hero_w, hero_h, 1) && !is_tile_under_sprite(screen, SCREEN_COLS, SCREEN_ROWS, new_x, new_y + 1, hero_w, hero_h, 2))
                    new_y += 1;
        }
        move_sprite(hero_sprite, new_x, new_y);
        draw_screen();
        draw_sprites();
        update_window();
    }
    destroy_window();
    return 0;
}
