#include <stdio.h>
#include "engine/backend.h"
#include "engine/graphics.h"
#include "engine/animation.h"
#include "engine/world.h"
#include "rooms.h"
#include "player.h"
#include "skull.h"
#include "generator.h"
#define TILE_SIZE 32 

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


#define SKULL_SPEED 2 // Скорость черепа в состояниях

// Идентификаторы состояний (уникальные для всех типов объектов)
enum {
    SKULL_LEFT,
    SKULL_RIGHT,
    SKULL_STAND
};

// Функции, которые выполняются один раз при переходе в состояние
void skull_left_first(object_t *obj)
{
    set_velocity(obj, vec3_create(-SKULL_SPEED, 0, 0));
}

void skull_right_first(object_t *obj)
{
    set_velocity(obj, vec3_create(SKULL_SPEED, 0, 0));
}

void skull_stand_first(object_t *obj)
{
    set_velocity(obj, vec3_create(0, 0, 0));
}

int main(int argc, char *argv[]) 
{
    create_window(1280, 800);
    set_tiles(TILE_SIZE, TILE_SIZE, "images/atlas.png");

    int map[SCREEN_ROWS][SCREEN_COLS]; // двумерный массив для карты
    int* screen[SCREEN_ROWS];          // массив указателей на строки карты
    for (int row = 0; row < SCREEN_ROWS; row++) {
        screen[row] = map[row];
    }

    image_t* hero = load_image("images/player/Sprite_left.png");
    int hero_w = image_width(hero);
    int hero_h = image_height(hero);
    sprite_t* hero_sprite = add_sprite(hero, 800, 494, 1);

    room_1_1(screen, SCREEN_COLS, SCREEN_ROWS);
    set_screen(screen, SCREEN_COLS, SCREEN_ROWS);

    animation_t* skull_left_anim = skull_left();
    animation_t* skull_right_anim = skull_right();
    sprite_t* skull_left_sprite = add_animation(skull_left_anim, 280, 584, 1);
    sprite_t* skull_right_sprite = add_animation(skull_right_anim, 360, 584, 1);

    int speed = 5;      // скорость перемещения влево вправо
    int up_speed = 7;   // скорость прыжка наверх
    int down_speed = 7; // скорость падения
    int jump_timer = 0; // время прыжка

    player_t* p = player_create(150, 604, 0);

    // регистрация состояний: id, анимация, функция при входе, функция каждый кадр
    image_t* stand_frames[1] = { load_image("images/skull/skull_0.png") };
    animation_t* state_left_anim = skull_left();
    animation_t* state_right_anim = skull_right();
    animation_t* state_stand_anim = create_animation(stand_frames, 1, 6, 1);

    register_state(SKULL_LEFT, state_left_anim, skull_left_first, NULL);
    register_state(SKULL_RIGHT, state_right_anim, skull_right_first, NULL);
    register_state(SKULL_STAND, state_stand_anim, skull_stand_first, NULL);

    // объект с начальным состоянием (позиция, скорость, ускорение, id состояния)
    object_t* skull_obj = add_object(
        vec3_create(640, 480, 1),
        vec3_create(0, 0, 0),
        vec3_create(0, 0, 0),
        SKULL_STAND
    );

    while (!is_quit()) 
    {
        int new_x = hero_sprite->x;
        int new_y = hero_sprite->y;
        int on_ground = is_tile_under_sprite(screen, SCREEN_COLS, SCREEN_ROWS, new_x, new_y + 1, hero_w, hero_h, 1);
        int on_ground2 = is_tile_under_sprite(screen, SCREEN_COLS, SCREEN_ROWS, new_x, new_y + 1, hero_w, hero_h, 2);
        int on_planform = is_tile_under_sprite(screen, SCREEN_COLS, SCREEN_ROWS, new_x, new_y + 1, hero_w, hero_h, 3);

        if (key_pressed("A")) 
        {
            if (!is_tile_under_sprite(screen, SCREEN_COLS, SCREEN_ROWS, new_x - speed, new_y, hero_w, hero_h, 1))
                new_x -= speed;
        }
        if (key_pressed("D")) 
        {
            if (!is_tile_under_sprite(screen, SCREEN_COLS, SCREEN_ROWS, new_x + speed, new_y, hero_w, hero_h, 1))
                new_x += speed;
        }
        if (key_pressed("W") && (on_ground || on_ground2)) {
            jump_timer = 15;
        }

        if (jump_timer > 0) 
        {
            if (!is_tile_under_sprite(screen, SCREEN_COLS, SCREEN_ROWS, new_x, new_y - up_speed, hero_w, hero_h, 1) &&
                !is_tile_under_sprite(screen, SCREEN_COLS, SCREEN_ROWS, new_x, new_y - up_speed, hero_w, hero_h, 2)) {
                new_y -= up_speed;
                jump_timer--;
            }
            else 
            {
                jump_timer = 0;
            }
        }
        else 
        {
            if (!is_tile_under_sprite(screen, SCREEN_COLS, SCREEN_ROWS, new_x, new_y + down_speed, hero_w, hero_h, 1) &&
                !is_tile_under_sprite(screen, SCREEN_COLS, SCREEN_ROWS, new_x, new_y + down_speed, hero_w, hero_h, 2)) {
                new_y += down_speed;
            }
            else 
            {
                while (!is_tile_under_sprite(screen, SCREEN_COLS, SCREEN_ROWS, new_x, new_y + 1, hero_w, hero_h, 1) &&
                    !is_tile_under_sprite(screen, SCREEN_COLS, SCREEN_ROWS, new_x, new_y + 1, hero_w, hero_h, 2)) {
                    new_y += 1;
                }
            }
        }

        move_sprite(hero_sprite, new_x, new_y);

        if (key_pressed("P")) 
        {
            pause_animation(skull_left_anim);
            pause_animation(skull_right_anim);
        }
        if (key_pressed("R")) 
        {
            resume_animation(skull_left_anim);
            resume_animation(skull_right_anim);
        }

        player_update(p, screen, SCREEN_COLS, SCREEN_ROWS);

        // смена состояний по клавишам 1, 2, 3 (только если состояние действительно меняется)
        if (key_pressed("1") && skull_obj->state != get_state(SKULL_LEFT)) 
        {
            object_set_state(skull_obj, SKULL_LEFT);
            printf("skull state: LEFT\n");
        }
        if (key_pressed("2") && skull_obj->state != get_state(SKULL_RIGHT)) 
        {
            object_set_state(skull_obj, SKULL_RIGHT);
            printf("skull state: RIGHT\n");
        }
        if (key_pressed("3") && skull_obj->state != get_state(SKULL_STAND)) 
        {
            object_set_state(skull_obj, SKULL_STAND);
            printf("skull state: STAND\n");
        }

        world_update(); // обновляет все объекты
        draw_screen();  // фон + спрайты
        update_window();
    }

    player_destroy(p);
    remove_object(skull_obj);
    destroy_animation(state_left_anim);
    destroy_animation(state_right_anim);
    destroy_animation(state_stand_anim);
    remove_sprite(skull_left_sprite);
    destroy_animation(skull_left_anim);
    remove_sprite(skull_right_sprite);
    destroy_animation(skull_right_anim);
    destroy_window();
    return 0;
}

