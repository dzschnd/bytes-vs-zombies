#include "plant.h"

void draw_mine_plant(int screen_x, int screen_y) {
    static const char mine_plant[3][8] = {
        { "  _\\_  " },
        { " / B \\ " },
        { " \\___/ " },
    };

    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 7; c++) {
            print_at(screen_x + c, screen_y + r, mine_plant[r][c], 1);
        }
    }
}
void create_plant(char next_command, cursor* crs, field* fld) {
    int is_cell_free = (zombie_positions[crs->x-1][crs->y-1] == 0) && (mine_plant_positions[crs->x-1][crs->y-1] == 0);
    int is_enough_coins = (current_coin_count >= 25);
    if (next_command == KEY_PLANT_MINE && is_cell_free && is_enough_coins) {
        int screen_x = crs->x * (fld->cell_width + 1) - 5;
        int screen_y = crs->y * (fld->cell_height + 1) - 2;
        draw_mine_plant(screen_x, screen_y);
        mine_plant_positions[crs->x-1][crs->y-1] = 1;

        current_coin_count -= 25;
        draw_footer();
    }
    fflush(stdout); 
}