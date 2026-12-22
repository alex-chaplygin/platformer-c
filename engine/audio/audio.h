#ifndef AUDIO_H
#define AUDIO_H

#define AUDIO_BUFFER_SIZE 1024
#define AUDIO_CHANNELS_COUNT 8

void audio_init();
void audio_close();
void play_tone(float freq, int on);

#endif 
