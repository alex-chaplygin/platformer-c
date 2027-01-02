#include <stdio.h>
#include "engine/engine.h"
#include "snake.h"
#include "mont.h"

/**
 * @brief Создает анимацию змейки.
 * @return Указатель на созданную анимацию или NULL.
 */
static animation_t *load_snake_animation(void)
{
    image_t *frames[4];
    char path[64];

    for (int i = 0; i < 4; i++) {
        snprintf(path, sizeof(path), "images/snake/snake_%d.png", i);
        frames[i] = load_image(path);

        if (!frames[i]) {
            fprintf(stderr, "Failed to load image: %s\n", path);
            return NULL;
        }
    }

    return create_animation(frames, 4, 6, 1);
}

// создать змею, tx, ty - координаты в тайлах верхнего левого тайла (сделать общий макрос)
void create_snake(map_t *m, int tx, int ty)
{
    CREATE_OBJECT(tx, ty, SNAKE_ID, SNAKE_LEFT);
}

/**
 * Инициализация состояний змейки
 */
void init_snake()
{
    animation_t *a = load_snake_animation();

    if (!a)
        return;

    register_state(SNAKE_LEFT, a, NULL, NULL, NULL);
}
