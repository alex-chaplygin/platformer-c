/**
 * synth.c - синтезатор: один канал, который играет синусоиду заданной
 * частоты.
 */
#include <math.h>
#include <stddef.h>
#include "synth.h"

#define NOTE_A4_FREQUENCY 440.0
#define SAMPLE_MAX 32767.0

static int sample_rate = 0;
static int volume = 0;
static int initialized = 0;

/**
 * Состояние канала и параметры ADSR.
 */
static struct {
    int playing; //играет ли нота
    int freq; //частота в герцах
    int frame; //время с начала ноты в отсчётах
    float phase; //фаза в радианах
    int attack; //длительность возрастания в отсчётах
    int decay; //длительность спада в отсчётах
    float sustain; //ровень громкости от 0 до 1
    int release; //длительность затухания в отсчётах
    int release_frame; //время после отпускания в отсчётах
    float release_level; //громкость в момент отпускания клавиши
} channel = {0, 0, 0, 0.0f, 0, 0, 1.0f, 0, 0, 0.0f};

/**
 * Вычислить уровень громкости во время Attack, Decay или Sustain.
 * @param frame время с начала ноты в отсчётах.
 * @return коэффициент громкости от 0 до 1.
 */
static float get_pressed_level(int frame)
{
    int decay_frame;

    if (channel.attack > 0 && frame < channel.attack)
        return (float)frame / channel.attack;

    decay_frame = frame - channel.attack;

    if (channel.decay > 0 && decay_frame < channel.decay) {
        return 1.0f - (1.0f - channel.sustain) *
            (float)decay_frame / channel.decay;
    }

    return channel.sustain;
}

/**
 * Получить текущий уровень ADSR с учётом состояния клавиши.
 * @return коэффициент громкости от 0 до 1.
 */
static float get_level(void)
{
    if (channel.playing)
        return get_pressed_level(channel.frame);

    if (channel.release <= 0 || channel.release_frame >= channel.release)
        return 0.0f;

    return channel.release_level *
        (1.0f - (float)channel.release_frame / channel.release);
}

/**
 * Завершить проигрывание и сбросить состояние канала.
 */
static void finish_note(void)
{
    channel.playing = 0;
    channel.phase = 0.0f;
    channel.release_frame = 0;
    channel.release_level = 0.0f;
}

/**
 * Инициализировать синтезатор.
 * @param rate частота дискретизации.
 * @param vol громкость от 0 до 100.
 * @return 1 при успехе, 0 при неверных параметрах.
 */
int synth_init(int rate, int vol)
{
    if (rate <= 0 || vol < 0 || vol > SYNTH_VOLUME_MAX)
        return 0;

    sample_rate = rate;
    volume = vol;
    finish_note();
    initialized = 1;

    return 1;
}

/**
 * Задать длительность Attack в отсчётах.
 * @param val длительность в отсчётах.
 */
void set_attack(int val)
{
    channel.attack = val;
}

/**
 * Задать длительность Decay в отсчётах.
 * @param val длительность в отсчётах.
 */
void set_decay(int val)
{
    channel.decay = val;
}

/**
 * Задать уровень Sustain от 0.0 до 1.0.
 * @param val уровень громкости.
 */
void set_sustain(float val)
{
    channel.sustain = val;
}

/**
 * Задать длительность Release в отсчётах.
 * @param val длительность в отсчётах.
 */
void set_release(int val)
{
    channel.release = val;
}

/**
 * Вычислить частоту музыкальной ноты относительно ноты Ля первой октавы.
 * @param note музыкальная нота.
 * @return частота в герцах или 0 при неверной ноте.
 */
double synth_note_frequency(note_t note)
{
    int n = (int)note;

    if (n < 0 || n >= NOTE_COUNT)
        return 0.0;

    return NOTE_A4_FREQUENCY * pow(2.0, (n - NOTE_A4) / 12.0);
}

/**
 * Начать проигрывание ноты и сбросить время и фазу канала.
 * @param note музыкальная нота.
 * @return 1 при успехе, 0 при ошибке.
 */
int synth_play_note(note_t note)
{
    double frequency = synth_note_frequency(note);

    if (!initialized || frequency <= 0.0 || frequency >= sample_rate / 2.0)
        return 0;

    channel.playing = 1;
    channel.freq = (int)frequency;
    channel.frame = 0;
    channel.phase = 0.0f;
    channel.release_frame = 0;
    channel.release_level = 0.0f;

    return 1;
}

/**
 * Отпустить клавишу и начать Release с текущего уровня громкости.
 * @return 1 при успехе, 0 если синтезатор не готов или нота не играет.
 */
int synth_stop_note(void)
{
    if (!initialized)
        return 0;

    if (!channel.playing)
        return 1;

    channel.release_level = get_pressed_level(channel.frame);
    channel.playing = 0;
    channel.release_frame = 0;

    if (channel.release == 0 || channel.release_level <= 0.0f)
        finish_note();

    return 1;
}

/**
 * Заполнить переданный буфер отсчётами синусоиды с огибающей ADSR.
 * @param buf адрес буфера.
 * @param size количество отсчётов.
 */
void synth_get_buffer(sample_t *buf, int size)
{
    float amplitude;
    float phase_step;
    float level;
    int i;

    if (buf == NULL || size <= 0)
        return;

    if (!initialized) {
        for (i = 0; i < size; i++)
            buf[i] = 0;
        return;
    }

    amplitude = (float)(SAMPLE_MAX * volume / SYNTH_VOLUME_MAX);
    phase_step = 2.0f * (float)M_PI * channel.freq / sample_rate;
    
    for (i = 0; i < size; i++) {
        if (!channel.playing) {
            buf[i] = 0;
            continue;
        }

        level = get_level();
        buf[i] = (sample_t)(amplitude * level * sinf(channel.phase));

        channel.phase += phase_step;

        if (channel.phase >= 2.0f * (float)M_PI)
            channel.phase -= 2.0f * (float)M_PI;

        channel.frame++;

        if (!channel.playing) {
            channel.release_frame++;

            if (channel.release_frame >= channel.release)
                finish_note();
        }
    }
}
