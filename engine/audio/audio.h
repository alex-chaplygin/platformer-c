#ifndef AUDIO_H
#define AUDIO_H

#define AUDIO_BUFFER_SIZE 1024
#define AUDIO_CHANNELS_COUNT 8
/// Частота дискретизации микшера в герцах
#define AUDIO_FREQ 44100
/// Максимальное количество загруженных звуков
#define AUDIO_MAX_SOUNDS 32

void audio_init();
void audio_close();
void play_tone(float freq, int on);
int load_sound(char *name);
int get_sound_length(int id);
int play_sound(int id);
void get_channel_buffer(int channel, short *buf, int size);

#endif 
