#ifndef STATES_H
#define STATES_H

 /**
  * Максимальное количество состояний, которое может хранить реестр
  */
#define MAX_STATES 64

typedef void (*action_f)(object_t *);

typedef struct {
    animation_t *animation;
    action_f first;
    action_f update;    
} state_t;


void register_state(int id, animation_t *a, action_f f, action_f u);

state_t *get_state(int id);
#endif
