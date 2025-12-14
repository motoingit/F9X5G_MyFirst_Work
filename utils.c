#include "utils.h"

// Move cursor
void gotoxy(int row, int col) {
    printf("\033[%d;%dH", row, col);
    fflush(stdout);
}

// Clear specific screen area
void clear_screen() {
    printf("\033[2J\033[H");
    fflush(stdout);
}

void clear_line(int row, int col, int len) {
    gotoxy(row, col);
    for (int i = 0; i < len; i++) printf(" ");
    fflush(stdout);
}

// Typewriter effect
void slow_print(const char* text) {
    while (*text) {
        printf("%c", *text++);
        usleep(DELAY_TEXT);
    }
}

// Standard Header
void draw_header() {
    clear_screen();
    printf(BOLD GREEN "\t\tHOSTEL MANAGEMENT SYSTEM 2.0\n" RESET);
    printf("\t================================================\n\n");
}

void press_enter_to_continue() {
    printf(YELLOW "\n\tPress [ENTER] to continue..." RESET);
    char temp[5];
    fgets(temp, sizeof(temp), stdin);
}

// --- Input Helpers (Replaces scanf/fgets mess) ---

void get_string_input(char *buffer, int size) {
    if (fgets(buffer, size, stdin) != NULL) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        }
    } else {
        buffer[0] = '\0';
    }
}

int get_int_input() {
    char buffer[20];
    get_string_input(buffer, 20);
    return atoi(buffer);
}

float get_float_input() {
    char buffer[20];
    get_string_input(buffer, 20);
    return strtof(buffer, NULL);
}

// --- Validation Helpers ---

int validate_room_number(int roomNum) {
    return (roomNum > 0 && roomNum < MAX_ROOMS);
}

int validate_mobile(const char *mobile) {
    if (strlen(mobile) != 10) return 0;
    for (int i = 0; i < 10; i++) {
        if (!isdigit((unsigned char)mobile[i])) return 0;
    }
    return 1;
}

int validate_date(const char *dateStr, int *d, int *m, int *y) {
    if (sscanf(dateStr, "%d-%d-%d", d, m, y) != 3) return 0;
    if (*d < 1 || *d > 31 || *m < 1 || *m > 12 || *y < 1900 || *y > 2100) return 0;
    return 1;
}