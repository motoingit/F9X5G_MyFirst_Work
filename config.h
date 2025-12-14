#ifndef CONFIG_H
#define CONFIG_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <ctype.h>
#include <time.h>

// --- Configuration Constants ---
#define MAX_ROOMS 101
#define DATA_FILE "hostel_data.bin"
#define ADMIN_USER "a"
#define ADMIN_PASS "a"

// --- UI Constants ---
#define DELAY_DOT 150000
#define DELAY_TEXT 8000

// --- ANSI Colors ---
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define CYAN    "\033[36m"
#define BOLD    "\033[1m"

// --- Structures ---

typedef struct {
    int day;
    int month;
    int year;
} Date;

typedef struct {
    int roomNumber;
    int roomType;   // 1: Single, 2: Double, 3: Triple
    float rent;
    float balance;
    
    // Guest Details
    char name[50];
    char mobile[20];
    char address[100];
    
    // Login for Guest (Optional feature from original code)
    char username[20];
    char password[20];
    
    Date checkInDate;
    int isOccupied; // 0 = Empty, 1 = Occupied
} Room;

#endif