#include "hostel.h"
#include "utils.h"

// Initialize room array with defaults
void init_rooms(Room *rooms) {
    // Room 0 reserved for Admin/System info
    rooms[0].roomNumber = 0;
    strcpy(rooms[0].name, "SYSTEM_ADMIN");
    rooms[0].isOccupied = 1;

    for (int i = 1; i < MAX_ROOMS; i++) {
        rooms[i].roomNumber = i;
        rooms[i].isOccupied = 0;
        rooms[i].balance = 0.0;
        strcpy(rooms[i].name, "NULL");
        strcpy(rooms[i].mobile, "NULL");
        strcpy(rooms[i].address, "NULL");
        
        // Pricing Logic
        if (i <= 50) {
            rooms[i].roomType = 1; // Single
            rooms[i].rent = 1000.0;
        } else if (i <= 80) {
            rooms[i].roomType = 2; // Double
            rooms[i].rent = 2000.0;
        } else {
            rooms[i].roomType = 3; // Triple
            rooms[i].rent = 3000.0;
        }
    }
}

void load_data(Room *rooms) {
    FILE *fp = fopen(DATA_FILE, "rb");
    if (!fp) {
        printf(YELLOW "\n\t[!] No existing data found. Starting fresh.\n" RESET);
        return;
    }
    fread(rooms, sizeof(Room), MAX_ROOMS, fp);
    fclose(fp);
}

void save_data(Room *rooms) {
    FILE *fp = fopen(DATA_FILE, "wb");
    if (fp) {
        fwrite(rooms, sizeof(Room), MAX_ROOMS, fp);
        fclose(fp);
        printf(GREEN "\n\t[✔] Data saved successfully.\n" RESET);
    } else {
        printf(RED "\n\t[X] Error saving data!\n" RESET);
    }
}

int admin_login() {
    char user[20], pass[20];
    int attempts = 3;

    while (attempts > 0) {
        draw_header();
        printf(BLUE "\t--- ADMIN LOGIN ---\n" RESET);
        printf("\n\tUsername: ");
        get_string_input(user, 20);
        printf("\tPassword: ");
        get_string_input(pass, 20);

        if (strcmp(user, ADMIN_USER) == 0 && strcmp(pass, ADMIN_PASS) == 0) {
            return 1;
        }

        attempts--;
        printf(RED "\n\tIncorrect credentials! %d attempts remaining.\n" RESET, attempts);
        usleep(DELAY_TEXT * 100);
    }
    return 0;
}

void display_vacancy(Room *rooms) {
    draw_header();
    printf(CYAN "\tAvailable Rooms:\n" RESET);
    printf("\t----------------------------------------------\n");
    int count = 0;
    for (int i = 1; i < MAX_ROOMS; i++) {
        if (!rooms[i].isOccupied) {
            printf("\t| Rm: %03d (Type %d) Rent: %.0f |", rooms[i].roomNumber, rooms[i].roomType, rooms[i].rent);
            count++;
            if (count % 2 == 0) printf("\n");
        }
    }
    printf("\n\t----------------------------------------------\n");
    printf(YELLOW "\n\tTotal Vacant: %d\n" RESET, count);
    press_enter_to_continue();
}

void display_all_occupants(Room *rooms) {
    draw_header();
    printf(BLUE "\t%-5s %-20s %-12s %-10s\n" RESET, "Rm#", "Name", "Mobile", "Balance");
    printf("\t-----------------------------------------------------\n");
    
    for (int i = 1; i < MAX_ROOMS; i++) {
        if (rooms[i].isOccupied) {
            printf("\t%03d   %-20s %-12s %-10.2f\n", 
                rooms[i].roomNumber, rooms[i].name, rooms[i].mobile, rooms[i].balance);
        }
    }
    press_enter_to_continue();
}

void allocate_room(Room *rooms) {
    int rNo;
    float payment;
    char buffer[100];
    
    draw_header();
    printf(BLUE "\t--- ALLOCATE ROOM ---\n\n" RESET);
    
    printf("\tEnter Room Number (1-100): ");
    rNo = get_int_input();
    
    if (!validate_room_number(rNo)) {
        printf(RED "\tInvalid Room Number.\n" RESET);
        press_enter_to_continue();
        return;
    }
    
    if (rooms[rNo].isOccupied) {
        printf(RED "\tRoom %d is already occupied by %s.\n" RESET, rNo, rooms[rNo].name);
        press_enter_to_continue();
        return;
    }

    printf(YELLOW "\tRoom Rent is: %.2f INR\n" RESET, rooms[rNo].rent);
    
    // --- Collect Data ---
    printf("\tEnter Guest Name: ");
    get_string_input(rooms[rNo].name, 50);
    
    do {
        printf("\tEnter Mobile (10 digits): ");
        get_string_input(rooms[rNo].mobile, 20);
    } while (!validate_mobile(rooms[rNo].mobile));
    
    printf("\tEnter Address: ");
    get_string_input(rooms[rNo].address, 100);
    
    printf("\tEnter Initial Payment: ");
    payment = get_float_input();
    
    // --- Finalize ---
    rooms[rNo].balance = rooms[rNo].rent - payment;
    
    // Set Date (Today)
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    rooms[rNo].checkInDate.day = tm.tm_mday;
    rooms[rNo].checkInDate.month = tm.tm_mon + 1;
    rooms[rNo].checkInDate.year = tm.tm_year + 1900;
    
    rooms[rNo].isOccupied = 1;
    
    printf(GREEN "\n\t[✔] Allocation Successful! Balance Pending: %.2f\n" RESET, rooms[rNo].balance);
    press_enter_to_continue();
}

void vacate_room(Room *rooms) {
    int rNo;
    draw_header();
    printf(RED "\t--- VACATE ROOM ---\n\n" RESET);
    
    printf("\tEnter Room Number to Vacate: ");
    rNo = get_int_input();

    if (!validate_room_number(rNo) || !rooms[rNo].isOccupied) {
        printf(RED "\tInvalid Room or Room is already empty.\n" RESET);
        press_enter_to_continue();
        return;
    }
    
    if (rooms[rNo].balance > 0) {
        printf(RED "\t[!] Cannot vacate. Outstanding balance: %.2f INR\n" RESET, rooms[rNo].balance);
        press_enter_to_continue();
        return;
    }
    
    // Reset Data
    rooms[rNo].isOccupied = 0;
    strcpy(rooms[rNo].name, "NULL");
    strcpy(rooms[rNo].mobile, "NULL");
    strcpy(rooms[rNo].address, "NULL");
    
    printf(GREEN "\n\t[✔] Room %d Vacated Successfully.\n" RESET, rNo);
    press_enter_to_continue();
}