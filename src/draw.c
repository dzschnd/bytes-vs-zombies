#include "draw.h"

static pthread_mutex_t screen_lock = PTHREAD_MUTEX_INITIALIZER;
void print_at(int x, int y, char ch, int keep_cursor) {
    pthread_mutex_lock(&screen_lock);
    int y_below_header = y + 3;
    if (keep_cursor) printf("\033[s");         
    printf("\033[%d;%dH%c", y_below_header, x, ch);        
    if (keep_cursor) printf("\033[u");         
    fflush(stdout);
    pthread_mutex_unlock(&screen_lock);
}