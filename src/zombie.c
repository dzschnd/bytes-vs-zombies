#include "zombie.h"

void lose_game(zombie* z) {
    usleep(500000);
    z->active = 0;
    game_running = 0;
    clear_screen();
    printf("\nGame Over! A zombie reached your base!\n");
    fflush(stdout);
    restore_terminal_input();
    exit(0);
}

void draw_expode_zombie(zombie* z, field* fld) {
    static const char frames[3][3][8] = {
        { "  ***  ", " * * * ", "  ***  " },
        { " * * * ", "  ***  ", " * * * " },
        { " *   * ", "  ***  ", " *   * " },
    };

    int x = z->position.x * (fld->cell_width + 1) - 5; 
    int y = z->position.y * (fld->cell_height + 1) - 2;

    for (int f = 0; f < 3; f++) {
        for (int r = 0; r < 3; r++) {
            for (int c = 0; c < 7; c++) {
                print_at(x + c, y + r, frames[f][r][c], 1);
            }
        }
        usleep(180000);
    }
    clear_cell(z->position.x, z->position.y, fld);
}

void detonate_zombie(zombie* z, field* fld) {
    draw_expode_zombie(z, fld);
    z->active = 0;
    mine_plant_positions[z->position.x-1][z->position.y-1] = 0;
}

void draw_zombie(int screen_x, int screen_y) {
    static const char frames[3][3][8] = {
        { " (o_o) ", " /|_|\\ ", " _/ \\_ " },
        { " (o_o) ", " /|_|\\ ", "  /\\   " }, 
        { " (o_o) ", " /|_|\\ ", " _\\ /_ " }, 
    };

    for (int f = 0; f < 3; f++) {
        for (int r = 0; r < 3; r++) {
            for (int c = 0; c < 7; c++) {
                print_at(screen_x + c, screen_y + r, frames[f][r][c], 1);
            }
        }
        usleep(600000);
    }
}

void* run_zombie(void *arg) {
    field *fld = arg;
    int vertical_spawn_cell = 1 + rand() % fld->vertical_cells;
    zombie z = {1, {fld->horizontal_cells, vertical_spawn_cell}};
    while (z.active) {
        int zombie_screen_x = z.position.x * (fld->cell_width + 1) - 5;
        int zombie_screen_y = z.position.y * (fld->cell_height + 1) - 2;
        zombie_positions[z.position.x-1][z.position.y-1] = 1;
        draw_zombie(zombie_screen_x, zombie_screen_y);
        clear_cell(z.position.x, z.position.y, fld);
        zombie_positions[z.position.x-1][z.position.y-1] = 0;
        z.position.x--; 
        if (mine_plant_positions[z.position.x-1][z.position.y-1] == 1) detonate_zombie(&z, fld);
        if (z.position.x < 1) lose_game(&z);
    }
    return NULL;
}

void* spawn_zombies(void *arg) {
    field *fld = arg;
    pthread_t th;
    while (game_running) {
        pthread_create(&th, NULL, run_zombie, fld);
        pthread_detach(th);
        usleep(3000000);
    }
    return NULL;
}

void init_zombies(field *fld) {
    pthread_t th;
    pthread_create(&th, NULL, spawn_zombies, fld);
    pthread_detach(th);
}