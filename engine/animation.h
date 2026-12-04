#ifndef ANIMATION_H
#define ANIMATION_H

#include "image.h"

typedef struct {
    image_t **frames;   
    int frame_count;    
    int speed;          
    int looping;        
    int current_frame;  
    int tick;
    int paused;
} animation_t;

animation_t* create_animation(image_t **frames, int frame_count, int speed, int looping);
void update_animation(animation_t *anim);
void pause_animation(animation_t *anim);
void resume_animation(animation_t *anim);
void draw_animation(animation_t *anim, int x, int y);
void destroy_animation(animation_t *anim);

#endif
