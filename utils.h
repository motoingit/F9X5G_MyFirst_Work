#ifndef UTILS_H
#define UTILS_H

#include "config.h"

void clear_screen();
void gotoxy(int row, int col);
void clear_line(int row, int col, int len);
void slow_print(const char* text);
void draw_header();
void press_enter_to_continue();

// Input Helpers
void get_string_input(char *buffer, int size);
int get_int_input();
float get_float_input();

// Validation Helpers
int validate_room_number(int roomNum);
int validate_mobile(const char *mobile);
int validate_date(const char *dateStr, int *d, int *m, int *y);

#endif