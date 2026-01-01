#ifndef GAME_H
#define GAME_H

#include <unistd.h> 
#include "draw.h"

#define KEY_UP 'w'
#define KEY_DOWN 's'
#define KEY_LEFT 'a'
#define KEY_RIGHT 'd'
#define KEY_PLANT_MINE 'b'
#define KEY_QUIT 'q'

#define FIELD_VERTICAL_CELLS 5
#define FIELD_HORIZONTAL_CELLS 20
#define CELL_WIDTH 7
#define CELL_HEIGHT 3
#define DEFAULT_CURSOR_POSTITION_X 1
#define DEFAULT_CURSOR_POSTITION_Y 1

#define WALL_CHAR '#'
#define VERTICAL_BORDER_CHAR '|'
#define HORIZONTAL_BORDER_CHAR '-'

typedef struct {
    int x;
    int y;
} cell_coord_t;

typedef cell_coord_t cursor;

typedef struct {
    int vertical_cells;
    int horizontal_cells;
    int cell_height;
    int cell_width;
} field;

extern int zombie_positions[FIELD_HORIZONTAL_CELLS][FIELD_VERTICAL_CELLS];
extern int mine_plant_positions[FIELD_HORIZONTAL_CELLS][FIELD_VERTICAL_CELLS];
extern int current_coin_count;
extern int game_running;

void draw_header(void);
void init_footer_render(void);
void draw_footer(void);
void* generate_coins(void*);
void clear_cell(int cell_x, int cell_y, field* fld);
void init_field(field* fld);
void clear_screen(void);
void move_cursor(char next_command, cursor* crs, field* fld);

#endif