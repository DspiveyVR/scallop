#ifndef COLORS_H
#define COLORS_H
#include <stdio.h>

void fg_bright_red(void) {
    printf("\033[0;91m");
}

void fg_green(void) {
    printf("\033[0;32m");
}

void clear(void) {
    printf("\033[0m");
}

#endif