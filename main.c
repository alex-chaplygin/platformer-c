/**
 * @file   main.c
 * @author alex <alex@alex-home>
 * @date   Fri Dec 11 07:40:22 2026
 * 
 * @brief  Главная программа игры
 * 
 */

#include <stdio.h>
#include "engine/engine.h"
#include "mont.h"
#include "rooms.h"
#include "skull.h"
#include "generator.h"
#include "plat.h"
#include "player.h"
#include "spider.h"
#include "snake.h"
#include "items.h"
#include "lives.h"

/// Объект игрока
object_t* player_obj;
/// Череп
object_t* skull_obj;
/// Текущий этаж
int cur_floor = 0;
/// Текущая комната
int cur_room = 0;
/// экран
int screen[SCREEN_ROWS * SCREEN_COLS];

typedef map_t * (*map_func)(int *);
/// Указатели на функции генерирующие комнату по номерам
map_func all_rooms[MAX_FLOOR][MAX_ROOM] = {
    {room_1_1},
    {room_2_1, room_2_2, room_2_3},
    {room_3_1, room_3_2, room_3_3, room_3_4, room_3_5},
    { room_4_1, room_4_2, room_4_3, room_4_4, room_4_5, room_4_6, room_4_7 },
    { room_5_1, room_5_2, room_5_3, room_5_4, room_5_5, room_5_6, room_5_7, room_5_8, room_5_9 },
    { [0] = room_6_1, [1] = room_6_2, [2] = room_6_3, [3] = room_6_4, [4] = room_6_5, [6] = room_6_7, [7] = room_6_8, [9] = room_6_10, [10] = room_6_11},
    { [1] = room_7_2, [2] = room_7_3, [3] = room_7_4, [9] = room_7_10, [12] = room_7_13 },
    { [0] = room_8_1,[1] = room_8_2, [2] = room_8_3, [3] = room_8_4, [5] = room_8_6, [6] = room_8_7, [7] = room_8_8, [8] = room_8_9, [9] = room_8_10, [10] = room_8_11, [11] = room_8_12, [12] = room_8_13, [13] = room_8_14, [14] = room_8_15 },
    { [9] = room_9_10},
    { room_10_1, room_10_2, room_10_3, room_10_4, room_10_5,
      room_10_6, room_10_7, room_10_8, room_10_9, room_10_10,
      room_10_11, room_10_12, room_10_13, room_10_14, room_10_15,
      room_10_16, room_10_17, room_10_18, room_10_19 },
};

/** 
 * Сменить карту
 */
void change_map()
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
	map_t *m = f(screen);
	if (cur_floor == 9 && cur_room >= 8 && cur_room <= 10) {
	    sprintf(buf, "images/atlas%d_blue.png", cur_floor + 1);
	} else {
	    sprintf(buf, "images/atlas%d.png", cur_floor + 1);
	}
	set_tiles(TILE_SIZE, TILE_SIZE, buf);
	map_free(get_current_map());
	set_current_map(m);
    }
}

/** 
 * Обработка нажатия клавиши
 *
 * @param key клавиша
 */
void key_pressed(char key)
{
    if (key == 'i') {
	cur_floor--;
	change_map();
    } else if (key == 'k') {
	cur_floor++;
	change_map();
    } else if (key == 'j') {
	cur_room--;
	change_map();
    } else if (key == 'l') {     
	cur_room++;
	change_map();
    } else if (key == '=' || key == '+') {
	add_life();
	printf("lives: %d\n", lives_count());
    } else if (key == '-') {
	remove_life();
	printf("lives: %d\n", lives_count());
    }
}

/** 
 * Отпускание клавиши
 *
 * @param key символ
 */
void key_released(char key)
{
}   

int main(int argc, char *argv[]) 
{
    create_window(1280, 800, "Montezuma's revenge");
    
    if (!player_register_states())
	printf("No player images\n");
    init_plats();
    init_spider();
    init_snake();
    init_items();
    init_lives();
    init_skulls();
    set_map_size(SCREEN_COLS, SCREEN_ROWS);
    change_map();
    set_key_down(key_pressed);
    set_key_up(key_released);
    engine_run();
    return 0;
}

