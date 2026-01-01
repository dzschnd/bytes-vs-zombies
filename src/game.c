#include "game.h"

int zombie_positions[FIELD_HORIZONTAL_CELLS][FIELD_VERTICAL_CELLS] = {0};
int mine_plant_positions[FIELD_HORIZONTAL_CELLS][FIELD_VERTICAL_CELLS] = {0};
int current_coin_count = 100;
int game_running = 1;

void init_footer_render(void) {
    draw_footer();
    pthread_t th;
    pthread_create(&th, NULL, generate_coins, NULL);
    pthread_detach(th);
}

void draw_header(void) {
    printf("\033[s");
    for (int row = 1; row <= 3; ++row) {    
        printf("\033[%d;1H\033[2K", row);     
    }
    printf("\033[1;1H=== Bytes vs Zombies ===");         
    printf("\033[2;1H[w] up  [s] down  [a] left  [d] right  [b] plant mine (25 coins)  [q] quit"); 
    printf("\033[3;1H");         
    printf("\033[u");
    fflush(stdout);
}

void draw_footer(void) {
    printf("\033[s");
    int row = FIELD_VERTICAL_CELLS * (CELL_HEIGHT + 1) + 6;
    printf("\033[%d;1H\033[2KCoins: %-5d", row, current_coin_count);
    printf("\033[u");
    fflush(stdout);
}

void* generate_coins(void*) {
    for (;;) {
        if (game_running == 0) break;
        usleep(120000);
        current_coin_count++;
        draw_footer();
    }
    return NULL;
}

void clear_cell(int cell_x, int cell_y, field* fld) {
    int start_x = cell_x * (fld->cell_width + 1) - (fld->cell_width - 1);
    int start_y = cell_y * (fld->cell_height + 1) - (fld->cell_height - 1);
    for (int i = 0; i < fld->cell_height; i++) {
        for (int j = 1; j < fld->cell_width; j++) {
            print_at(start_x + j, start_y + i, ' ', 1);
        }
    }
}
void init_field(field* fld) {
    int w = fld->horizontal_cells * (fld->cell_width) + fld->horizontal_cells+4;
    int h = fld->vertical_cells * (fld->cell_height) + fld->vertical_cells+2;

    for (int i = 1; i < w; i++) {
        for (int j = 1; j < h; j++) {
            if (i == 1 || i == w - 1 || j == 1 || j == h - 1) 
                print_at(i, j, WALL_CHAR, 1);
            else if ((j-1) % (fld->cell_height+1) == 0) {
                print_at(i, j, HORIZONTAL_BORDER_CHAR, 1);
            }
            else if ((i-2) % (fld->cell_width+1) == 0) {
                print_at(i, j, VERTICAL_BORDER_CHAR, 1);
            }
            else 
                print_at(i, j, ' ', 1);
        }
    }
    print_at(5, 3, ' ', 0);
    draw_footer();
    fflush(stdout); 
}

void clear_screen(void) {
    printf("\033[2J\033[H");  
    fflush(stdout);
}

void move_cursor(char next_command, cursor* crs, field* fld) {
    if (next_command == KEY_UP && crs->y > 1) crs->y--;
    if (next_command == KEY_DOWN && crs->y < fld->vertical_cells) crs->y++;
    if (next_command == KEY_LEFT && crs->x > 1) crs->x--;
    if (next_command == KEY_RIGHT && crs->x < fld->horizontal_cells) crs->x++;

    int screen_x = crs->x * (fld->cell_width + 1) - 3;
    int screen_y = crs->y * (fld->cell_height + 1) - 1;
    print_at(screen_x, screen_y, ' ', 0);
    fflush(stdout); 
}