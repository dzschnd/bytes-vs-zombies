#include "terminal.h"

static struct termios orig, raw;
int setup_terminal_input(void) {
    if (tcgetattr(STDIN_FILENO, &orig) == -1) return 1;
    raw = orig;
    raw.c_lflag &= ~(ICANON | ECHO);  
    raw.c_cc[VMIN] = 1;              
    raw.c_cc[VTIME] = 0;

    if (tcsetattr(STDIN_FILENO, TCSANOW, &raw) == -1) return 1;
    return 0;
}

int restore_terminal_input(void) {
    if (tcsetattr(STDIN_FILENO, TCSANOW, &orig)) return 1; 
    return 0;
}