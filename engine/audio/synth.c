/*
 * synth.c - синтезатор: один канал, который играет синусоиду заданной
 * частоты.
 */
#include <math.h>
#include "synth.h"

#define NOTE_A4_FREQUENCY 440.0
#define SAMPLE_MAX 32767.0
/*
 * buffer - буфер отсчётов синтезатора.
 */
static sample_t buffer[SYNTH_BUFFER_SIZE];

/*
 * sample_rate - частота дискретизации в отсчётах в секунду.
 */
static int sample_rate = 0;

/*
 * volume - громкость от 0 до SYNTH_VOLUME_MAX.
 */
static int volume = 0;

/*
 * initialized - признак того, что синтезатор инициализирован:
 */
static int initialized = 0;

/*
 * synth_init - инициализировать синтезатор.
 * Параметры:
 *   rate - частота дискретизации в отсчётах в секунду (больше 0)
 *   vol  - громкость от 0 до SYNTH_VOLUME_MAX
 */
int synth_init(int rate, int vol)
{
    int i;

    if (rate <= 0 || vol < 0 || vol > SYNTH_VOLUME_MAX)
        return 0;

    sample_rate = rate;
    volume = vol;
    for (i = 0; i < SYNTH_BUFFER_SIZE; i++)
        buffer[i] = 0;
    initialized = 1;

    return 1;
}
/*
 * synth_note_frequency - частота ноты.
 * Параметры:
 *   note - нота
 */
double synth_note_frequency(note_t note)
{
    int n = (int)note;

    if (n < 0 || n >= NOTE_COUNT)
        return 0.0;

    return NOTE_A4_FREQUENCY * pow(2.0, (n - NOTE_A4) / 12.0);
}

// Генерация прямоугольного сигнала
// t — время, freq — частота сигнала
double generate_square(double t, double freq)
{
    double s = sin(2.0 * M_PI * freq * t);
    return (s >= 0.0) ? 1.0 : -1.0;
}

// Генерация треугольного сигнала
// t — время, freq — частота сигнала
double generate_triangle(double t, double freq)
{
    return (2.0 / M_PI) * asin(sin(2.0 * M_PI * freq * t));
}

// Генерация сигнала с частотной модуляцией (FM)
// carrier_freq — частота несущего сигнала
// mod_freq — частота модулирующего сигнала
// mod_index — глубина модуляции.
double generate_fm(double t, double carrier_freq, double mod_freq, double mod_index)
{
    double modulator = sin(2.0 * M_PI * mod_freq * t);
    return sin(2.0 * M_PI * carrier_freq * t + mod_index * modulator);
}

/*
 * synth_play_note - проиграть ноту: заполнить буфер синусоидой частоты
 * этой ноты с текущей громкостью. Прежнее содержимое буфера заменяется.
 * Параметры:
 *   note - нота
 */
int synth_play_note(note_t note)
{
    double frequency = synth_note_frequency(note);
    double amplitude;
    double step;
    int i;

    if (!initialized || frequency <= 0.0 || frequency >= sample_rate / 2.0)
        return 0;

    amplitude = SAMPLE_MAX * volume / SYNTH_VOLUME_MAX;
    step = 2.0 * M_PI * frequency / sample_rate;

    for (i = 0; i < SYNTH_BUFFER_SIZE; i++)
        buffer[i] = (sample_t)(amplitude * sin(step * i));

    return 1;
}
/*
 * synth_get_buffer - буфер отсчётов синтезатора.
 */
const sample_t *synth_get_buffer(void)
{
    return buffer;
}
/*
 * synth_get_sample_rate - частота дискретизации синтезатора.
 */
int synth_get_sample_rate(void)
{
    return sample_rate;
}
