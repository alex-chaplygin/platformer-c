#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "../backend.h"
#include "test.h"

void key_down(char key)
{
    printf("key up %c\n", key);
}

void key_up(char key)
{
    printf("key up %c\n", key);
}

/** 
 * Тест таймера. Рисуем через 1 секунду в случайном месте
 *
 * @param interval 
 * @param data 
 *
 * @return 
 */
unsigned int timer(unsigned int interval, void *data)
{
    int x = rand() % 800;
    int y = rand() % 600;
    draw_image(data, x, y);
    return interval;
}

int main()
{
    create_window(800, 600, "Test");
    set_fps(60);
    image_t *image = load_image("../../images/skull/skull_0.png");
    set_key_down(key_down);
    set_key_up(key_up);
    int id = set_timer(1000, timer, image);
    while (!is_quit()) {
	draw_image(image, 0, 0);
	draw_part_image(image, 32, 0, 32, 56, 64, 0);
        update_window();
    }
    remove_timer(id);
    destroy_window();
    return 0;
}
