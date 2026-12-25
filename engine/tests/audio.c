#include <stdio.h>
#include <string.h>
#include <SDL2/SDL.h>
#include "../audio/audio.h"
#include "test.h"

/// Игровой звук шагов при ходьбе (44100 Гц, моно, 16 бит, 58556 отсчётов)
#define SOUND_WALK "tests/sounds/walk.wav"
/// Игровой звук подбора предмета (44100 Гц, моно, 16 бит, 39207 отсчётов)
#define SOUND_ITEM "tests/sounds/item.wav"

/**
 * Проверка загрузки двух игровых WAV-файлов, их сохранённых длин
 * и обработки некорректных имён файлов и идентификаторов
 */
void test_load_sound()
{
    printf("test_load_sound\n");
    int id1 = load_sound(SOUND_WALK);
    int id2 = load_sound(SOUND_ITEM);
    ASSERT(id1 == 0);
    ASSERT(id2 == 1);
    ASSERT(get_sound_length(id1) == 58556);
    ASSERT(get_sound_length(id2) == 39207);
    ASSERT(load_sound(NULL) == -1);
    ASSERT(load_sound("tests/sounds/no_such.wav") == -1);
    ASSERT(get_sound_length(5) == -1);
}

/**
 * Проверка распределения звуков по свободным каналам,
 * последовательного чтения буфера канала, обнуления пустого канала
 * и отказа при занятости всех каналов микшера
 */
void test_channels()
{
    printf("test_channels\n");
    short buf[AUDIO_BUFFER_SIZE];
    int ch1 = play_sound(0);
    int ch2 = play_sound(0);
    int ch3 = play_sound(1);
    ASSERT(ch1 > 0 && ch2 > 0 && ch3 > 0);
    ASSERT(ch1 != ch2 && ch2 != ch3 && ch1 != ch3);

    int blocks = 0;
    int loud = 0;
    int len = get_sound_length(0);
    while (blocks * AUDIO_BUFFER_SIZE < len) {
        memset(buf, 0, sizeof(buf));
        get_channel_buffer(ch1, buf, AUDIO_BUFFER_SIZE);
        for (int i = 0; i < AUDIO_BUFFER_SIZE; i++) {
            if (buf[i] != 0) {
                loud = 1;
                break;
            }
        }
        blocks++;
    }
    ASSERT(blocks == (len + AUDIO_BUFFER_SIZE - 1) / AUDIO_BUFFER_SIZE);
    ASSERT(loud == 1);

    buf[0] = 1234;
    get_channel_buffer(ch1, buf, AUDIO_BUFFER_SIZE);
    ASSERT(buf[0] == 0); // звук закончился, буфер заполнен тишиной
    ASSERT(play_sound(0) == ch1); // освободился именно канал ch1

    while (play_sound(0) >= 0); // занять все каналы
    ASSERT(play_sound(0) == -1);
    ASSERT(play_sound(7) == -1); // такого звука нет
}

/**
 * Проверка одновременного проигрывания двух игровых звуков через микшер SDL
 */
void test_play_two_sounds()
{
    printf("test_play_two_sounds\n");
    audio_init();
    int ch1 = play_sound(0);
    int ch2 = play_sound(1);
    ASSERT(ch1 >= 0 && ch2 >= 0 && ch1 != ch2);
    SDL_Delay(1600); // walk.wav длится ~1.33 с + запас на буферизацию
    int ch3 = play_sound(0);
    ASSERT(ch3 == ch1); // оба канала освободились
    audio_close();
}

int main(int argc, char *argv[])
{
    test_load_sound();
    test_channels();
    test_play_two_sounds();
    return 0;
}
