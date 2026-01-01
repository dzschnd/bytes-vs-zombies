#ifndef ZOMBIE_H
#define ZOMBIE_H

#include <stdlib.h>  
#include "game.h"
#include "terminal.h"

extern int zombie_running;

typedef struct {
    int active;
    cell_coord_t position;
} zombie;

void lose_game(zombie* z);
void detonate_zombie(zombie* z, field* fld);
void draw_expode_zombie(zombie* z, field* fld);
void* run_zombie(void *arg);
void* spawn_zombies(void *arg);
void init_zombies(field *fld);

#endif