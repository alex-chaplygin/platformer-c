#include <stdio.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include "backend.h"

SDL_Window   *window   = NULL; // указатель на окно
SDL_Renderer *renderer = NULL; // указатель на рендерер
Uint32 frame_delay = 1000 / 60; // задержка в миллисекундах для обновления окна
Uint32 last_frame_time = 0; // ремя с начала последнего кадра
int quit_flag = 0; // флаг выхода из программы
int window_width;
int window_height;
/// указатель на пользовательскую функцию нажатия клавиши
void (*key_down_func)(char) = NULL;
/// указатель на пользовательскую функцию отпускания клавиши
void (*key_up_func)(char) = NULL;

/**
 * @brief Создает окно с заданной шириной и высотой.
 * @param width Значение ширины окна.
 * @param height Значение высоты окна.
 * @param title Заголовок окна.
 */
void create_window(int width, int height, char *title)
{
    SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER);
    IMG_Init(IMG_INIT_PNG);
    window = SDL_CreateWindow(title, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height, SDL_WINDOW_SHOWN);
    window_width = width;
    window_height = height;
    if (!window) {
        printf("Ошибка создания окна: %s\n", SDL_GetError());
        return;
    }
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        printf("Ошибка создания рендерера: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        return;
    }
    last_frame_time = SDL_GetTicks();
}

/**
 * @brief Уничтожает окно и освобождает ресурсы.
 */
void destroy_window()
{
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    IMG_Quit();
    SDL_Quit();
}

/**
 * @brief Задаёт fps игры.
 * @param fps Fps, который задаёт пользователь.
 */
void set_fps(int fps) {
    if (fps <= 0)
        fps = 60;
    frame_delay = 1000 / fps;
}

/**
 * Задать функцию нажатия клавиши
 *
 * @param func функция
 */
void set_key_down(void (*func)(char))
{
    key_down_func = func;
}

/**
 * Задать функцию отпускания клавиши
 *
 * @param func функция
 */
void set_key_up(void (*func)(char))
{
    key_up_func = func;
}

// обработчик таймера, вызывается в отдельном потоке SDL
static Uint32 SDLCALL timer_callback(Uint32 interval, void *data)
{
    int (*callback)(int, void *) = data;
    int next = callback(interval, NULL);
    if (next <= 0)
        return 0;
    return next;
}

/**
 * Создать таймер
 *
 * @param interval интервал в миллисекундах
 * @param callback обработчик, возвращает следующий интервал или 0
 * @return номер таймера или 0 при ошибке
 */
int set_timer(int interval, int (*callback)(int, void *))
{
    if (interval <= 0 || callback == NULL)
        return 0;
    return SDL_AddTimer(interval, timer_callback, callback);
}

/**
 * Удалить таймер по номеру
 *
 * @param id номер таймера
 */
void remove_timer(int id)
{
    SDL_RemoveTimer(id);
}

/**
 * @brief Загружает изображение из файла.
 * @param path Путь к файлу изображения.
 * @return Загруженное изображение в виде структуры image_t, или NULL в случае ошибки.
 */
image_t* load_image(char *path)
{
    SDL_Texture* texture = IMG_LoadTexture(renderer, path);
    if (!texture) {
        printf("Ошибка загрузки изображения: %s\n", SDL_GetError());
        return NULL;
    }
    int w, h;
    SDL_QueryTexture(texture, NULL, NULL, &w, &h);
    return make_image(w, h, (void*)texture);
}

/**
 * @brief Рисует изображение на окне в заданных координатах.
 * @param im Изображение для рисования.
 * @param x Координата X для размещения изображения.
 * @param y Координата Y для размещения изображения.
 */
void draw_image(image_t *im, int x, int y)
{
    SDL_Rect place = {x, y, im->width, im->height};
    SDL_RenderCopy(renderer, (SDL_Texture*)im->data, NULL, &place);
}

/**
 * @brief Рисует часть изображения на окне в заданных координатах.
 * @param im Изображение для рисования.
 * @param part_x Координата X верхнего левого угла части изображения.
 * @param part_y Координата Y верхнего левого угла части изображения.
 * @param part_w Ширина части изображения.
 * @param part_h Высота части изображения.
 * @param x Координата X для размещения изображения.
 * @param y Координата Y для размещения изображения.
 */
void draw_part_image(image_t *im, int part_x, int part_y, int part_w, int part_h, int x, int y)
{
    SDL_Rect part = {part_x, part_y, part_w, part_h};
    SDL_Rect place = {x, y, part_w, part_h};
    SDL_RenderCopy(renderer, (SDL_Texture*)im->data, &part, &place);
}

/**
 * Установить область отсечения
 *
 * @param x координата x левого вернего угла области
 * @param y координата x левого вернего угла области
 * @param w ширина области
 * @param h высота области
 */
void set_clip_rect(int x, int y, int w, int h)
{
    SDL_Rect clipRect = {x, y, w, h};
    SDL_RenderSetClipRect(renderer, &clipRect);
}

/**
 * @brief Проверяет, был ли запрос на выход из программы.
 * @return 1, если был запрос на выход, иначе 0.
 */
int is_quit()
{
    return quit_flag;
}

/**
 * @brief Обновляет окно, обрабатывает события и отображает содержимое.
 */
void update_window()
{
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT)
            quit_flag = 1;
	else if (event.type == SDL_KEYDOWN) {
	    if (key_down_func)
		key_down_func(event.key.keysym.sym);
	} else if (event.type == SDL_KEYUP) {
	    if (key_up_func)
		key_up_func(event.key.keysym.sym);
	}
    }

    SDL_RenderPresent(renderer);

    if (frame_delay > 0) {
        Uint32 current_time = SDL_GetTicks();
        Uint32 elapsed = current_time - last_frame_time;
        if (elapsed < frame_delay) {
            SDL_Delay(frame_delay - elapsed);
        }
    }
    last_frame_time = SDL_GetTicks();
}
