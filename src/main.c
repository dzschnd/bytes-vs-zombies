#include "terminal.h"
#include "plant.h"
#include "zombie.h"

int main(void) {
    setup_terminal_input();
    
    cursor crs = {DEFAULT_CURSOR_POSTITION_X, DEFAULT_CURSOR_POSTITION_Y};
    field fld = {FIELD_VERTICAL_CELLS, FIELD_HORIZONTAL_CELLS, CELL_HEIGHT, CELL_WIDTH};
    
    draw_header();
    init_field(&fld);
    init_footer_render();
    init_zombies(&fld);
    for (;;) {
        char next_command;
        if (read(STDIN_FILENO, &next_command, 1) != 1) break;
        if (next_command == KEY_QUIT) {
            game_running = 0;
            clear_screen();
            break;
        };
        move_cursor(next_command, &crs, &fld);
        create_plant(next_command, &crs, &fld);
    }

    restore_terminal_input();
    return 0;
}