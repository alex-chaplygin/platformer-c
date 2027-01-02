#include <stdio.h>
#include "engine/engine.h"
#include "input.h"
#include "player.h"
#include "mont.h"
#include "generator.h"
#include "sounds.h"
#include "lives.h"
#include "player.h"

/// Была ли нажата клавиша пробел
int jump_pressed = 0;

/** 
 * Принадлежит ли тайл лестнице
 *
 * @param t тайл
 *
 * @return 1 - лестница, иначе 0
 */
int is_ladder(int t)
{
    return t == TILE_LADDER_LEFT || t == TILE_LADDER_RIGHT || t == TILE_LADDER_TOP_LEFT || t == TILE_LADDER_TOP_RIGHT;
}

/** 
 * Принадлежит ли тайл верёвке
 *
 * @param t тайл
 *
 * @return 1 - верёвка, иначе 0
 */
int is_rope(int t)
{
    return t == TILE_ROPE || t == TILE_ROPE_START;
}

/** 
 * Обработка клавиши в состоянии по лестнице или веревке
 *
 * @param k клавиша
 */
void handle_ladder_rope(char k)
{
    switch (k)
	{
	case 'w':
	    set_velocity(player_object, vec3_create(0, -PLAYER_SPEED, 0));
	    resume_animation(player_object->sprite->anim);
	    if (player_object->current_state == PLAYER_ROPE)
		play_sound(ROPE_SOUND);
	    else
		play_sound(LADDER_SOUND);
	    break;
	case 's':
	    set_velocity(player_object, vec3_create(0, PLAYER_SPEED, 0));
	    resume_animation(player_object->sprite->anim);
	    if (player_object->current_state == PLAYER_ROPE)
		play_sound(ROPE_SOUND);
	    else
		play_sound(LADDER_SOUND);
	    break;
	case ' ':
	    jump_pressed = 1;
	    break;
	case 'd':
	    if (jump_pressed && player_object->current_state == PLAYER_ROPE) {
		jump_pressed = 0;
		object_set_state(player_object, PLAYER_JUMP_RIGHT);
		set_accel(player_object, vec3_create(PLAYER_SPEED, -PLAYER_SPEED, 0));
		play_sound(JUMP_SOUND);
	    }
	    break;
	case 'a':
	    if (jump_pressed && player_object->current_state == PLAYER_ROPE) {
		jump_pressed = 0;
		object_set_state(player_object, PLAYER_JUMP_LEFT);
		set_accel(player_object, vec3_create(-PLAYER_SPEED, -PLAYER_SPEED, 0));
		play_sound(JUMP_SOUND);
	    }
	    break;
	default:
	    break;
	}
}

/** 
 * Игрок идёт
 *
 * @param dir -1 - влево, 1 - вправо 
 */
void player_do_walk(int dir)
{
    int s = dir < 0 ? PLAYER_WALK_LEFT : PLAYER_WALK_RIGHT;
    set_velocity(player_object, vec3_create(dir * PLAYER_SPEED, 0, 0));
    object_set_state(player_object, s);
    play_sound(STEPS_SOUND);
}

/** 
 * Игрок совершает прыжок
 */
void player_do_jump()
{
    if (player_object->current_state == PLAYER_WALK_RIGHT || player_object->current_state == PLAYER_STAND_RIGHT)
	object_set_state(player_object, PLAYER_JUMP_RIGHT);
    else
	object_set_state(player_object, PLAYER_JUMP_LEFT);
    set_accel(player_object, vec3_create(0, -PLAYER_ACC, 0));
    play_sound(JUMP_SOUND);
}

/** 
 * Игрок пытается полезть по лестнице или веревке
 */
void player_ladder_rope(char k)
{
    int dir = (k == 'w') ? -1 : 1;
    map_t *m = get_current_map();
    int tile_up = get_map_vector_tile(m, player_object->pos.x, player_object->pos.y, TILE_SIZE, -1);
    int tile_down = get_map_vector_tile(m, player_object->pos.x, player_object->pos.y, TILE_SIZE, TILE_SIZE/2 + TILE_SIZE * PLAYER_SIZE);
    printf("tile up: %d tile down %d\n", tile_up, tile_down);
    if (is_ladder(tile_up) || is_ladder(tile_down)) {
	player_object->pos.x = (player_object->pos.x / TILE_SIZE + 1) * TILE_SIZE - TILE_SIZE/2;
	player_object->pos.y += dir * PLAYER_SPEED;
	set_velocity(player_object, vec3_create(0, dir * PLAYER_SPEED, 0));
	object_set_state(player_object, PLAYER_LADDER);
	play_sound(LADDER_SOUND);
    } else if (is_rope(tile_up) || is_rope(tile_down)) {
	set_velocity(player_object, vec3_create(0, 0, 0));
	player_object->pos.x = (player_object->pos.x / TILE_SIZE + 1) * TILE_SIZE - TILE_SIZE/2;
	player_object->pos.y += dir * PLAYER_SPEED;
	set_velocity(player_object, vec3_create(0, dir * PLAYER_SPEED, 0));
	object_set_state(player_object, PLAYER_ROPE);
	play_sound(ROPE_SOUND);
    }
}

/**
 * Функция обрабатывает действие при нажатии клавиш.
 * Подробные сведения в mont.rst
 *
 * @param char k - символ, который был нажат
 */
void mont_key_down(char k)
{
    void change_map();
    if (k == 'i') {
	map_remove_nodelete_object(get_current_map(), player_object);
	cur_floor--;
	cur_room--;
	change_map();
    } else if (k == 'k') {
	map_remove_nodelete_object(get_current_map(), player_object);
	cur_floor++;
	cur_room++;
	change_map();
    } else if (k == 'j') {
	map_remove_nodelete_object(get_current_map(), player_object);
	cur_room--;
	change_map();
    } else if (k == 'l') {     
	map_remove_nodelete_object(get_current_map(), player_object);
	cur_room++;
	change_map();
    } else if (k == '=' || k == '+') {
	add_life();
	printf("lives: %d\n", lives_count());
    } else if (k == '-') {
	remove_life();
	printf("lives: %d\n", lives_count());
    } else    
	switch (player_object->current_state) {
	case PLAYER_WALK_LEFT:
	case PLAYER_WALK_RIGHT:
	case PLAYER_STAND_LEFT:
	case PLAYER_STAND_RIGHT:
	    switch (k) {
	    case 'a':
		player_do_walk(-1);
		break;
	    case 'd':
		player_do_walk(1);
		break;
	    case ' ':
		player_do_jump();
		break;
	    case 'w':
	    case 's':
		player_ladder_rope(k);
		break;
	    default:
		break;
	    }
	    break;
	case PLAYER_ROPE:
	case PLAYER_LADDER:
	    handle_ladder_rope(k);
	    break;
	default:
	    break;
	}
}

/**
 * Функция обрабатывает действие при отпускании клавиш.
 * Подробные сведения в mont.rst
 *
 * @param char k - символ, который был отпущен
 */

void mont_key_up(char k)
{
    switch (player_object->current_state)
	{
	case PLAYER_WALK_LEFT:
	    if (k == 'a') {
		set_velocity(player_object, vec3_create(0, 0, 0));
		object_set_state(player_object, PLAYER_STAND_LEFT);
	    }
	    break;
	case PLAYER_WALK_RIGHT:
	    if (k == 'd') {
		set_velocity(player_object, vec3_create(0, 0, 0));
		object_set_state(player_object, PLAYER_STAND_RIGHT);
	    }
	    break;
	case PLAYER_ROPE:
	case PLAYER_LADDER:
	    if (k == 'w' || k == 's') {
		set_velocity(player_object, vec3_create(0, 0, 0));
		pause_animation(player_object->sprite->anim);
	    }
	default:
	    break;
	}
    if (k == ' ' && jump_pressed)
	jump_pressed = 0;
}
