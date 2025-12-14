#ifndef HOSTEL_H
#define HOSTEL_H

#include "config.h"

void init_rooms(Room *rooms);
void load_data(Room *rooms);
void save_data(Room *rooms);

int admin_login();
void display_vacancy(Room *rooms);
void display_all_occupants(Room *rooms);
void allocate_room(Room *rooms);
void vacate_room(Room *rooms);
void edit_room_details(Room *rooms);

#endif