#ifndef TERMINAL_H
#define TERMINAL_H

#include <unistd.h>
#include <termios.h>

int setup_terminal_input(void);
int restore_terminal_input(void);

#endif