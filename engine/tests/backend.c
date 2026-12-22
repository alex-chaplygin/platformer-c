#include <stdio.h>
#include <string.h>
#include <SDL2/SDL.h>
#include "../backend.h"
#include "test.h"

extern SDL_Window *window;
extern SDL_Renderer *renderer;
extern Uint32 frame_delay;

// Размеры и заголовок окна
void test_create_window()
{
    printf("test_create_window\n");
    create_window(800, 600, "Test");
    ASSERT(window != NULL);
    ASSERT(renderer != NULL);
    ASSERT(window_width == 800);
    ASSERT(window_height == 600);
    ASSERT(strcmp(SDL_GetWindowTitle(window), "Test") == 0);
    ASSERT(is_quit() == 0);
}

// При нулевом FPS устнавливается задержка как для 60 кадров
void test_set_fps()
{
    printf("test_set_fps\n");
    set_fps(50);
    ASSERT(frame_delay == 20);
    set_fps(0);
    ASSERT(frame_delay == 16);
    set_fps(60);
    ASSERT(frame_delay == 16);
}

// Загрузка картинки и проверка её размеров
void test_load_image()
{
    printf("test_load_image\n");
    image_t *image = load_image("../images/skull/skull_0.png");
    ASSERT(image != NULL);
    if (image == NULL)
        return;

    ASSERT(image->width == 64);
    ASSERT(image->height == 56);
    SDL_DestroyTexture(image->data);
    free_image(image);
}

Uint32 get_pixel(int x, int y)
{
    SDL_Rect point = {x, y, 1, 1};
    Uint32 color = 0;
    SDL_RenderReadPixels(renderer, &point, SDL_PIXELFORMAT_RGBA32, &color, sizeof(color));
    return color;
}

// Отрисовка всей картинки и её правой половины
void test_draw_image()
{
    printf("test_draw_image\n");
    image_t *image = load_image("../images/skull/skull_0.png");
    ASSERT(image != NULL);
    if (image == NULL)
        return;

    SDL_RenderClear(renderer);
    draw_image(image, 0, 0);
    // В skull_0.png точка (40, 24) белая, в RGBA это 0xffffffff.
    ASSERT(get_pixel(40, 24) == 0xffffffff);

    draw_part_image(image, 32, 0, 32, 56, 64, 0);
    // От начала правой половины до этой точки 8 пикселей, поэтому x = 64 + 8.
    ASSERT(get_pixel(72, 24) == 0xffffffff);
    SDL_DestroyTexture(image->data);
    free_image(image);
}

char pressed, released;

void key_down(char key)
{
    pressed = key;
}

void key_up(char key)
{
    released = key;
}

// Нажатие и отпускание клавиши A
void test_keys()
{
    printf("test_keys\n");
    set_key_down(key_down);
    set_key_up(key_up);

    SDL_Event event = {0};
    event.type = SDL_KEYDOWN;
    event.key.keysym.sym = SDLK_a;
    SDL_PushEvent(&event);
    update_window();
    ASSERT(pressed == 'a');
    ASSERT(released == 0);

    event.type = SDL_KEYUP;
    SDL_PushEvent(&event);
    update_window();
    ASSERT(released == 'a');
}

int timer(int interval, void *data)
{
    (void)data;
    SDL_Event event = {0};
    event.type = SDL_USEREVENT;
    event.user.code = interval;
    SDL_PushEvent(&event);
    if (interval == 1000)
        return 50;
    return 0;
}

// Первый вызов через секунду, второй через 50 мс, затем остановка
void test_set_timer()
{
    printf("test_set_timer\n");
    ASSERT(set_timer(0, timer) == 0);
    ASSERT(set_timer(100, NULL) == 0);

    SDL_Event event = {0};
    SDL_FlushEvents(SDL_FIRSTEVENT, SDL_LASTEVENT);
    Uint32 start = SDL_GetTicks();
    int id = set_timer(1000, timer);
    ASSERT(id > 0);
    ASSERT(SDL_WaitEventTimeout(&event, 2000) == 1);
    ASSERT(event.type == SDL_USEREVENT);
    ASSERT(event.user.code == 1000);
    ASSERT(SDL_GetTicks() - start >= 900);
    ASSERT(SDL_WaitEventTimeout(&event, 500) == 1);
    ASSERT(event.type == SDL_USEREVENT);
    ASSERT(event.user.code == 50);
    ASSERT(SDL_WaitEventTimeout(&event, 150) == 0);
}

// Удаление таймера до первого срабатывания
void test_remove_timer()
{
    printf("test_remove_timer\n");
    int id = set_timer(100, timer);
    ASSERT(id > 0);
    remove_timer(id);
    SDL_Delay(200);
    ASSERT(SDL_HasEvent(SDL_USEREVENT) == 0);
}

// Проверка флага выхода после закрытия окна
void test_quit()
{
    printf("test_quit\n");
    SDL_Event event = {0};
    event.type = SDL_QUIT;
    SDL_PushEvent(&event);
    update_window();
    ASSERT(is_quit() == 1);
}

int main()
{
    test_create_window();
    test_set_fps();
    test_load_image();
    test_draw_image();
    test_keys();
    test_set_timer();
    test_remove_timer();
    test_quit();
    destroy_window();
    return 0;
}
