#include <stdio.h>
#include "../engine/engine.h"
#include "../player.h"
#include "../engine/tests/test.h"

extern object_t *touched_enemy;

 int removed_count, restart_count;
 object_t *removed_obj;

/* заглушки */
image_t *load_image(char *name) { return NULL; }
animation_t *create_animation(image_t **f, int c, int s, int l) { return NULL; }
void register_state(int id, animation_t *a, action_f f, action_f u) {}
int synth_play_note(note_t note) { return 0; }
void remove_object(object_t *o) { removed_count++; removed_obj = o; }
void player_restart() { restart_count++; }

 animation_t anim = { .frame_count = 2 };
 sprite_t sprite = { .anim = &anim };
 object_t player = { .sprite = &sprite };

 void reset(void)
{
    removed_count = restart_count = 0;
    removed_obj = NULL;
    touched_enemy = NULL;
    player_start_touch_enemy(&player);
    anim.current_frame = anim.frame_count - 1;  /* анимация закончилась */
}

 void test_enemy_remembered(void)
{
    object_t enemy = {0};
    reset();
    touched_enemy = &enemy;
    player_touch_enemy(&player);
    ASSERT(removed_count == 1 && removed_obj == &enemy);
    ASSERT(restart_count == 1);
}

 void test_enemy_not_remembered(void)
{
    reset();
    player_touch_enemy(&player);
    ASSERT(removed_count == 0);
    ASSERT(restart_count == 1);
}

int main()
{
    test_enemy_remembered();
    test_enemy_not_remembered();
    return 0;
}