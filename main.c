#include "config.h"
#include "utils.h"
#include "hostel.h"

// Define the Room Array here
Room rooms[MAX_ROOMS];

int main() {
    init_rooms(rooms);
    load_data(rooms);
    
    if (!admin_login()) {
        printf(RED "\n\tSystem Terminated due to security failure.\n" RESET);
        return 1;
    }

    int choice, subChoice;

    while (1) {
        draw_header();
        printf(BLUE "\t[1]" RESET " Reports / View Data\n");
        printf(BLUE "\t[2]" RESET " Allocation / Management\n");
        printf(BLUE "\t[3]" RESET " Save & Exit\n");
        printf("\n\tEnter Command: ");
        choice = get_int_input();

        switch (choice) {
            case 1: // Reports
                draw_header();
                printf("\t[1] View All Occupants\n");
                printf("\t[2] View Vacancy\n");
                printf("\t[0] Back\n");
                printf("\n\tSelection: ");
                subChoice = get_int_input();
                
                if (subChoice == 1) display_all_occupants(rooms);
                else if (subChoice == 2) display_vacancy(rooms);
                break;

            case 2: // Management
                draw_header();
                printf("\t[1] Allocate New Room\n");
                printf("\t[2] Vacate Room\n");
                printf("\t[0] Back\n");
                printf("\n\tSelection: ");
                subChoice = get_int_input();
                
                if (subChoice == 1) allocate_room(rooms);
                else if (subChoice == 2) vacate_room(rooms);
                break;

            case 3: // Exit
                save_data(rooms);
                printf(YELLOW "\tExiting System... Goodbye!\n" RESET);
                return 0;

            default:
                printf(RED "\tInvalid Command.\n" RESET);
                usleep(DELAY_TEXT * 50);
        }
    }
    return 0;
}