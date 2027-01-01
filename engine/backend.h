#ifndef BACKEND_H
#define BACKEND_H

#include "image.h"

void create_window(int width, int height, char *title);
void destroy_window();
void set_fps(int fps);
unsigned int set_timer(unsigned int interval, unsigned int (*callback)(unsigned int, void *), void *data);
void remove_timer(int id);
image_t* load_image(char *path);
void draw_image(image_t *im, int x, int y);
void draw_part_image(image_t *im, int part_x, int part_y, int part_w, int part_h, int x, int y);
int is_quit();
void update_window();
void set_key_down(void (*func)(char));
void set_key_up(void (*func)(char));

extern int window_width;
extern int window_height;

#endif
