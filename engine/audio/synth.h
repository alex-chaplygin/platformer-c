#ifndef SYNTH_H
#define SYNTH_H

#include <stdint.h>

#define SYNTH_BUFFER_SIZE 22050
#define SYNTH_VOLUME_MAX 100

typedef int16_t sample_t;

typedef enum {
    NOTE_C4, NOTE_CS4, NOTE_D4, NOTE_DS4, NOTE_E4, NOTE_F4,
    NOTE_FS4, NOTE_G4, NOTE_GS4, NOTE_A4, NOTE_AS4, NOTE_B4,
    NOTE_C5, NOTE_CS5, NOTE_D5, NOTE_DS5, NOTE_E5, NOTE_F5,
    NOTE_FS5, NOTE_G5, NOTE_GS5, NOTE_A5, NOTE_AS5, NOTE_B5,
    NOTE_COUNT
} note_t;

/** Инициализация синтезатора: частота дискретизации и громкость. */
int synth_init(int sample_rate, int volume);

/** Длительность нарастания в отсчётах. */
void set_attack(int val);
/** Длительность спада в отсчётах. */
void set_decay(int val);
/** Уровень удержания громкости от 0 до 1. */
void set_sustain(float val);
/** Длительность затухания в отсчётах. */
void set_release(int val);

/** Запуск ноты. */
int synth_play_note(note_t note);
/** Начало затухания ноты. */
int synth_stop_note(void);
/** Заполнение буфера: buf — адрес, size — количество отсчётов. */
void synth_get_buffer(sample_t *buf, int size);

#endif
