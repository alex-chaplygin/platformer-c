#ifndef SOUNDS_H
#define SOUNDS_H

typedef enum {
	STEPS_SOUND,
	JUMP_SOUND,
	LADDER_SOUND,
	ROPE_SOUND
} sound_t;

void play_sound(sound_t s);

#endif
