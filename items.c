#include <stdio.h>
#include "engine/engine.h"
#include "mont.h"

static void add_item_state(int id, const char *name)
{
    image_t *frame[1];
    char path[64];

    snprintf(path, sizeof(path), "images/items/%s_0.png", name);
    frame[0] = load_image(path);
    if (frame[0])
        register_state(id, create_animation(frame, 1, 1, 1), NULL, NULL, NULL);
}

// создать предметы (общий код через макрос)
// tx, ty - координаты в тайлах левого верхнего угла предмета
void create_blue_key(map_t *m, int tx, int ty)
{
    CREATE_OBJECT(tx, ty, BLUE_KEY_ID, ITEM_BLUE_KEY);
}

void create_red_key(map_t *m, int tx, int ty)
{
    CREATE_OBJECT(tx, ty, RED_KEY_ID, ITEM_RED_KEY);
}

void create_cyan_key(map_t *m, int tx, int ty)
{
    CREATE_OBJECT(tx, ty, CYAN_KEY_ID, ITEM_CYAN_KEY);
}

void create_torch(map_t *m, int tx, int ty)
{
    CREATE_OBJECT(tx, ty, TORCH_ID, ITEM_TORCH);
}

void create_sword(map_t *m, int tx, int ty)
{
    CREATE_OBJECT(tx, ty, SWORD_ID, ITEM_SWORD);
}

void create_amulet(map_t *m, int tx, int ty)
{
    CREATE_OBJECT(tx, ty, AMULET_ID, ITEM_AMULET);
}

void create_jewel(map_t *m, int tx, int ty)
{
    CREATE_OBJECT(tx, ty, JEWEL_ID, ITEM_JEWEL);
}

/** 
 * Зарегистрировать все состояния предметов
 */
void init_items()
{
    add_item_state(ITEM_BLUE_KEY, "blue_key");
    add_item_state(ITEM_RED_KEY, "red_key");
    add_item_state(ITEM_CYAN_KEY, "cyan_key");
    add_item_state(ITEM_TORCH, "torch");
    add_item_state(ITEM_SWORD, "sword");
    add_item_state(ITEM_AMULET, "amulet");
    add_item_state(ITEM_JEWEL, "jewel");
}
