/**
 * @file   main.c
 * @author alex <alex@alex-home>
 * @date   Fri Dec 11 07:40:22 2026
 * 
 * @brief  Главная программа игры
 * 
 */

#include <stdio.h>
#include "engine/backend.h"
#include "engine/graphics.h"
#include "engine/animation.h"
#include "engine/object.h"
#include "engine/map.h"
#include "engine/engine.h"
#include "rooms.h"
#include "skull.h"
#include "generator.h"
#include "plat.h"

#define TILE_SIZE 32 
#define MAX_FLOOR 10
#define MAX_ROOM 10

/// Череп
object_t* skull_obj;
/// Текущий этаж
int cur_floor = 0;
/// Текущая комната
int cur_room = 0;
int* screen[SCREEN_ROWS];          // массив указателей на строки карты
typedef void (*map_func)(int**);
/// Указатели на функции генерирующие комнату по номерам
map_func all_rooms[MAX_FLOOR][MAX_ROOM] = {{room_1_1},
					   {room_2_1, room_2_2, room_2_3},
					   {room_3_1, room_3_2, room_3_3, room_3_4, room_3_5},
};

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
    printf("skull state: LEFT\n");
    set_velocity(obj, vec3_create(-SKULL_SPEED, 0, 0));
}

void skull_right_first(object_t *obj)
{
    printf("skull state: RIGHT\n");
    set_velocity(obj, vec3_create(SKULL_SPEED, 0, 0));
}

void skull_stand_first(object_t *obj)
{
    set_velocity(obj, vec3_create(0, 0, 0));
}

/** 
 * Установить экран на текущий этаж
 */
void set_cur_screen()
{
    char buf[30];
    printf("set screen %d %d\n", cur_floor, cur_room);
    if (cur_floor < 0)
	cur_floor = 0;
    if (cur_floor >= MAX_FLOOR)
	cur_floor = MAX_FLOOR - 1;
    if (cur_room < 0)
	cur_room = 0;
    if (cur_room >= MAX_ROOM)
	cur_room = MAX_ROOM - 1;
    map_func f = all_rooms[cur_floor][cur_room];
    if (f) {
	f(screen);
	sprintf(buf, "images/atlas%d.png", cur_floor + 1);
	set_tiles(TILE_SIZE, TILE_SIZE, buf);
	set_screen(screen, SCREEN_COLS, SCREEN_ROWS);
    }
}

void input()
{
    if (key_pressed("A")) 
	object_set_state(skull_obj, SKULL_LEFT);
    else if (key_pressed("D")) 
	object_set_state(skull_obj, SKULL_RIGHT);
    else if (key_pressed("W")) {
	object_set_state(skull_obj, SKULL_STAND);
	set_velocity(skull_obj, vec3_create(0, -SKULL_SPEED, 0));
    } else if (key_pressed("S")) {
	object_set_state(skull_obj, SKULL_STAND);
	set_velocity(skull_obj, vec3_create(0, SKULL_SPEED, 0));
    } else if (key_pressed("I")) {
	cur_floor--;
	set_cur_screen();
    } else if (key_pressed("K")) {
	cur_floor++;
	set_cur_screen();
    } else if (key_pressed("J")) {
	cur_room--;
	set_cur_screen();
    } else if (key_pressed("L")) {     
	cur_room++;
	set_cur_screen();
    } else
	object_set_state(skull_obj, SKULL_STAND);
}

int main(int argc, char *argv[]) 
{
    create_window(1280, 800);
    set_tiles(TILE_SIZE, TILE_SIZE, "images/atlas1.png");

    int map[SCREEN_ROWS][SCREEN_COLS]; // двумерный массив для карты
    for (int row = 0; row < SCREEN_ROWS; row++) {
        screen[row] = map[row];
    }
    room_1_1(screen);
    set_screen(screen, SCREEN_COLS, SCREEN_ROWS);

    animation_t* skull_left_anim = skull_left();
    animation_t* skull_right_anim = skull_right();
    sprite_t* skull_left_sprite = add_animation(skull_left_anim, 280, 584, 1);
    sprite_t* skull_right_sprite = add_animation(skull_right_anim, 360, 584, 1);

    // регистрация состояний: id, анимация, функция при входе, функция каждый кадр
    image_t* stand_frames[1] = { load_image("images/skull/skull_0.png") };
    animation_t* state_left_anim = skull_left();
    animation_t* state_right_anim = skull_right();
    animation_t* state_stand_anim = create_animation(stand_frames, 1, 6, 1);

    register_state(SKULL_LEFT, state_left_anim, skull_left_first, NULL);
    register_state(SKULL_RIGHT, state_right_anim, skull_right_first, NULL);
    register_state(SKULL_STAND, state_stand_anim, skull_stand_first, NULL);

    // объект с начальным состоянием (позиция, скорость, ускорение, id состояния)
    skull_obj = create_object(
        vec3_create(640, 480, 1),
        vec3_create(0, 0, 0),
        vec3_create(0, 0, 0),
        SKULL_STAND
    );
    world_init(2, 2);
    set_map_size(SCREEN_COLS, SCREEN_ROWS);
    /*set_map(screen, 0, 0);
    set_map(screen, 0, 1);
    set_map(screen, 1, 0);
    set_map(screen, 1, 1);*/
    add_object(skull_obj);
    set_input_func(input);
    create_track(9, 29, SCREEN_ROWS - 5);
    create_platform(9, 3, SCREEN_ROWS - 5);
    //set_player_obj(skull_obj);
    engine_run();
    destroy_animation(state_left_anim);
    destroy_animation(state_right_anim);
    destroy_animation(state_stand_anim);
    remove_sprite(skull_left_sprite);
    destroy_animation(skull_left_anim);
    remove_sprite(skull_right_sprite);
    destroy_animation(skull_right_anim);
    return 0;
}

