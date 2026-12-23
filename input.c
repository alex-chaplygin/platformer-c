#include "engine/engine.h"
#include "input.h"
#include "player.h"
#include "mont.h"
#include "generator.h"
#include "sounds.h"

#define TILE_SIZE 32 
#define PLAYER_SIZE 2
#define PLAYER_SPEED 5

extern object_t* player_obj;

static int jump_pressed = 0;

// Есть ли лестница в точке (px, py) в пикселях.
static int is_ladder_at(int x, int y)
{
	if (x < 0 || y < 0)
		return 0;
	return get_tile(x, y) == TILE_LADDER_LEFT || get_tile(x, y) == TILE_LADDER_RIGHT 
	|| get_tile(x, y) == TILE_LADDER_TOP_LEFT || get_tile(x, y) == TILE_LADDER_TOP_RIGHT;
}

// Есть ли веревка в точке (px, py) в пикселях.
static int is_rope_at(int x, int y)
{
	if (x < 0 || y < 0)
		return 0;
	return get_tile(x, y) == TILE_ROPE || get_tile(x, y) == TILE_ROPE_START;
}

static void handle_ladder_rope(char k)
{
	switch (k)
	{
		case 'w':
			set_velocity(player_obj, vec3_create(0, -PLAYER_SPEED, 0));
			if (player_obj->current_state == PLAYER_ROPE)
				play_sound(ROPE_SOUND);
			else
				play_sound(LADDER_SOUND);
			break;
		case 's':
			set_velocity(player_obj, vec3_create(0, PLAYER_SPEED, 0));
			if (player_obj->current_state == PLAYER_ROPE)
				play_sound(ROPE_SOUND);
			else
				play_sound(LADDER_SOUND);
			break;
		case ' ':
			jump_pressed = 1;
			break;
		case 'd':
			if (jump_pressed && player_obj->current_state == PLAYER_ROPE)
			{
				jump_pressed = 0;
				object_set_state(player_obj, PLAYER_JUMP_RIGHT);
				set_accel(player_obj, vec3_create(PLAYER_SPEED, -PLAYER_SPEED, 0));
				play_sound(JUMP_SOUND);
			}
			break;
		case 'a':
			if (jump_pressed && player_obj->current_state == PLAYER_ROPE)
			{
				jump_pressed = 0;
				object_set_state(player_obj, PLAYER_JUMP_LEFT);
				set_accel(player_obj, vec3_create(-PLAYER_SPEED, -PLAYER_SPEED, 0));
				play_sound(JUMP_SOUND);
			}
			break;
		default:
			break;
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
	switch (player_obj->current_state)
	{
	case PLAYER_WALK_LEFT:
	case PLAYER_WALK_RIGHT:
	case PLAYER_STAND_LEFT:
	case PLAYER_STAND_RIGHT:
		switch (k)
		{
		case 'a':
			set_velocity(player_obj, vec3_create(-PLAYER_SPEED, 0, 0));
			object_set_state(player_obj, PLAYER_WALK_LEFT);
			play_sound(STEPS_SOUND);
			break;
		case 'd':
			set_velocity(player_obj, vec3_create(PLAYER_SPEED, 0, 0));
			object_set_state(player_obj, PLAYER_WALK_RIGHT);
			play_sound(STEPS_SOUND);
			break;
		case ' ':
			if (player_obj->current_state == PLAYER_WALK_RIGHT || player_obj->current_state == PLAYER_STAND_RIGHT)
				object_set_state(player_obj, PLAYER_JUMP_RIGHT);
			else
				object_set_state(player_obj, PLAYER_JUMP_LEFT);
			set_accel(player_obj, vec3_create(0, -PLAYER_SPEED, 0));
			play_sound(JUMP_SOUND);
			break;
		case 'w':
		case 's':
			if (is_ladder_at(player_obj->pos.x + TILE_SIZE, player_obj->pos.y - 1) ||
				is_ladder_at(player_obj->pos.x + TILE_SIZE, player_obj->pos.y + 1 + TILE_SIZE * PLAYER_SIZE))
			{
				object_set_state(player_obj, PLAYER_LADDER);
				play_sound(LADDER_SOUND);
			}
			else if (is_rope_at(player_obj->pos.x + TILE_SIZE, player_obj->pos.y - 1) ||
					is_rope_at(player_obj->pos.x + TILE_SIZE, player_obj->pos.y + 1 + TILE_SIZE * PLAYER_SIZE))
			{
				object_set_state(player_obj, PLAYER_ROPE);
				play_sound(ROPE_SOUND);
			}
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
	switch (player_obj->current_state)
	{
	case PLAYER_WALK_LEFT:
		if (k == 'a')
		{
			set_velocity(player_obj, vec3_create(0, 0, 0));
			object_set_state(player_obj, PLAYER_STAND_LEFT);
		}
		break;
	case PLAYER_WALK_RIGHT:
		if (k == 'd')
		{
			set_velocity(player_obj, vec3_create(0, 0, 0));
			object_set_state(player_obj, PLAYER_STAND_RIGHT);
		}
		break;
	case PLAYER_ROPE:
	case PLAYER_LADDER:
		if (k == 'w' || k == 's')
			set_velocity(player_obj, vec3_create(0, 0, 0));
		break;
	default:
		break;
	}

	if (k == ' ' && jump_pressed)
		jump_pressed = 0;
}
