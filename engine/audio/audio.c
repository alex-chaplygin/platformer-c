#include "audio.h"
#include <SDL2/SDL.h>
#include <math.h>
#include <string.h>

#define M_PI 3.14159265358979323846

// Структура аудиоканала с буфером данных 
typedef struct {
    short buffer[AUDIO_BUFFER_SIZE];
} AudioChannel;

static AudioChannel g_channels[AUDIO_CHANNELS_COUNT]; // Массив всех аудиоканалов
static SDL_AudioDeviceID g_dev = 0; // Открытое аудиоустройство 

static float g_freq = 440.0f; // Частота волны
static int g_play = 0; // Флаг проигрывания
static float g_phase = 0.0f; // Фаза синусоиды

/**
 * Заполняет буфер указанного канала синусоидой в формате short.
 */
static void generate_tone(int channel, int samples)
{
    if (!g_play || channel < 0 || channel >= AUDIO_CHANNELS_COUNT) {
        return;
    }

    float inc = 2.0f * (float)M_PI * g_freq / 44100.0f;
    for (int i = 0; i < samples; i++) {
        // Амплитуда ~20% от максимума short 
        g_channels[channel].buffer[i] = (short)(6553.0f * sinf(g_phase));
        g_phase += inc;
        if (g_phase >= 2.0f * (float)M_PI) {
            g_phase -= 2.0f * (float)M_PI;
        }
    }
}

/**
 * Микшер каналов звука.
 * Соединяет аудиоданные из буферов всех каналов в выходной поток.
 *
 * @param ud владелец
 * @param stream буфер, который необходимо заполнить новыми данными
 * @param len длина буфера в байтах
 */
static void mixer(void* ud, Uint8* stream, int len)
{
    (void)ud;
    short* out = (short*)stream;
    int n = len / sizeof(short);

    memset(out, 0, len);

    int samples = (n < AUDIO_BUFFER_SIZE) ? n : AUDIO_BUFFER_SIZE;

    generate_tone(0, samples);

    for (int i = 0; i < samples; i++) {
        int mixed = 0;

        for (int ch = 0; ch < AUDIO_CHANNELS_COUNT; ch++) {
            mixed += g_channels[ch].buffer[i];
            g_channels[ch].buffer[i] = 0;
        }

        mixed = mixed >> 3;
        
        // Ограничение диапазона 
        if (mixed > 32767) {
            mixed = 32767;
        } else if (mixed < -32768) {
            mixed = -32768;
        }

        
        out[i] = (short)mixed;
    }
}

/**
 * Инициализация аудио
 */
void audio_init()
{
    memset(g_channels, 0, sizeof(g_channels));
    g_phase = 0.0f;
    g_play = 0;

    SDL_Init(SDL_INIT_AUDIO);

    SDL_AudioSpec w, h;
    SDL_zero(w);
    w.freq = 44100;
    w.format = AUDIO_S16SYS; // Целый со знаком, 16 бит (short)
    w.channels = 1;
    w.samples = AUDIO_BUFFER_SIZE;
    w.callback = mixer;

    g_dev = SDL_OpenAudioDevice(NULL, 0, &w, &h, 0);
    if (g_dev != 0) {
        SDL_PauseAudioDevice(g_dev, 0);
    }
}

/**
 * Закрытие аудио
 */
void audio_close()
{
    if (g_dev != 0) {
        SDL_PauseAudioDevice(g_dev, 1);
        SDL_CloseAudioDevice(g_dev);
        g_dev = 0;
    }

    memset(g_channels, 0, sizeof(g_channels));
    g_play = 0;
    SDL_QuitSubSystem(SDL_INIT_AUDIO);
}

/**
 * Устанавливает частоту звука и флаг воспроизведения в 0-й канал.
 */
void play_tone(float freq, int on)
{
    if (g_dev != 0) {
        SDL_LockAudioDevice(g_dev);
    }
    g_freq = freq;
    g_play = on;
    if (g_dev != 0) {
        SDL_UnlockAudioDevice(g_dev);
    }
}
