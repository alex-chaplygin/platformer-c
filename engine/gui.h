#ifndef GUI_H
#define GUI_H

#include "image.h"
#include "animation.h"
#include "graphics.h"

typedef struct gui_element_t gui_element_t;

typedef struct gui_elements_list_t {
    gui_element_t *elem;              // элемент списка
    struct gui_elements_list_t *next; // указатель на следующий элемент списка
} gui_elements_list_t;

struct gui_element_t {
    sprite_t *sprite;              // изображение элемента
    gui_elements_list_t *children; // список дочерних элементов
};

gui_element_t *create_gui_element(image_t *im, int x, int y, int z);
void gui_add_child(gui_element_t *elem, gui_element_t *child);

#endif
