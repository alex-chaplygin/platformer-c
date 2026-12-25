#include "audio.h"
#include <SDL2/SDL.h>
#include <math.h>
#include <string.h>
#include <stdlib.h>

#define M_PI 3.14159265358979323846

/// Первый канал для звуков (0-й канал занят тоном play_tone)
#define FIRST_SOUND_CHANNEL 1

// Структура аудиоканала с буфером данных 
typedef struct {
    short buffer[AUDIO_BUFFER_SIZE];
    short *data; /**< Указатель на текущую позицию в данных звука */
    int left;    /**< Количество оставшихся отсчётов, 0 — канал свободен */
} AudioChannel;

/// Структура загруженного оцифрованного звука
typedef struct {
    short *data; /**< Отсчёты звука в формате микшера */
    int len;     /**< Длина звука в отсчётах */
} Sound;

static AudioChannel g_channels[AUDIO_CHANNELS_COUNT]; // Массив всех аудиоканалов
/// Массив загруженных звуков
Sound g_sounds[AUDIO_MAX_SOUNDS];
/// Количество загруженных звуков
int g_sounds_count = 0;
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
 * Функция освобождения памяти всех загруженных звуков
 */
void free_sounds()
{
    for (int i = 0; i < g_sounds_count; i++) {
        free(g_sounds[i].data);
        g_sounds[i].data = NULL;
        g_sounds[i].len = 0;
    }
    g_sounds_count = 0;
}

/**
 * Функция заполнения буфера данными звука, проигрываемого на канале.
 * После копирования сдвигает указатель на данные и уменьшает остаток.
 * Если канал свободен или звук закончился раньше конца буфера,
 * оставшаяся часть буфера заполняется нулями.
 *
 * @param channel номер канала
 * @param buf буфер, который необходимо заполнить
 * @param size размер буфера в отсчётах
 */
void get_channel_buffer(int channel, short *buf, int size)
{
    if (channel < 0 || channel >= AUDIO_CHANNELS_COUNT || buf == NULL || size <= 0) {
        return;
    }

    AudioChannel *c = &g_channels[channel];
    if (c->left <= 0 || c->data == NULL) {
        memset(buf, 0, size * sizeof(short));
        c->left = 0;
        return;
    }

    int count = (size < c->left) ? size : c->left;
    memcpy(buf, c->data, count * sizeof(short));
    if (count < size) {
        memset(buf + count, 0, (size - count) * sizeof(short));
    }
    c->data += count;
    c->left -= count;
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

    for (int ch = FIRST_SOUND_CHANNEL; ch < AUDIO_CHANNELS_COUNT; ch++) {
        get_channel_buffer(ch, g_channels[ch].buffer, samples);
    }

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
    free_sounds();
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

/**
 * Функция загрузки звука из WAV-файла с приведением к формату микшера
 * (44100 Гц, 16 бит, один канал) и сохранением его длины
 *
 * @param name имя WAV-файла
 * @return идентификатор загруженного звука или -1 при ошибке
 */
int load_sound(char *name)
{
    SDL_AudioSpec spec;
    SDL_AudioCVT cvt;
    Uint8 *wav;
    Uint32 wav_len;

    if (name == NULL || g_sounds_count >= AUDIO_MAX_SOUNDS) {
        return -1;
    }
    if (SDL_LoadWAV(name, &spec, &wav, &wav_len) == NULL) {
        return -1;
    }
    if (wav_len == 0) {
        SDL_FreeWAV(wav);
        return -1;
    }
    if (SDL_BuildAudioCVT(&cvt, spec.format, spec.channels, spec.freq,
                          AUDIO_S16SYS, 1, AUDIO_FREQ) < 0) {
        SDL_FreeWAV(wav);
        return -1;
    }
    cvt.len = wav_len;
    cvt.buf = malloc(wav_len * cvt.len_mult);
    if (cvt.buf == NULL) {
        SDL_FreeWAV(wav);
        return -1;
    }
    memcpy(cvt.buf, wav, wav_len);
    SDL_FreeWAV(wav);
    if (SDL_ConvertAudio(&cvt) < 0) {
        free(cvt.buf);
        return -1;
    }

    g_sounds[g_sounds_count].data = (short *)cvt.buf;
    g_sounds[g_sounds_count].len = cvt.len_cvt / sizeof(short);
    return g_sounds_count++;
}

/**
 * Функция получения длины загруженного звука по идентификатору
 *
 * @param id идентификатор звука
 * @return длина звука в отсчётах или -1, если идентификатор некорректен
 */
int get_sound_length(int id)
{
    if (id < 0 || id >= g_sounds_count) {
        return -1;
    }
    return g_sounds[id].len;
}

/**
 * Функция добавления звука в первый свободный канал микшера.
 * Позволяет проигрывать несколько звуков одновременно.
 *
 * @param id идентификатор звука, возвращённый load_sound
 * @return номер занятого канала или -1, если звук не найден или нет свободных каналов
 */
int play_sound(int id)
{
    int channel = -1;

    if (id < 0 || id >= g_sounds_count) {
        return -1;
    }
    if (g_dev != 0) {
        SDL_LockAudioDevice(g_dev);
    }
    for (int ch = FIRST_SOUND_CHANNEL; ch < AUDIO_CHANNELS_COUNT; ch++) {
        if (g_channels[ch].left == 0) {
            channel = ch;
            break;
        }
    }
    if (channel >= 0) {
        g_channels[channel].data = g_sounds[id].data;
        g_channels[channel].left = g_sounds[id].len;
    }
    if (g_dev != 0) {
        SDL_UnlockAudioDevice(g_dev);
    }
    return channel;
}
