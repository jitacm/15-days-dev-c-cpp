#include "hotel.h"
#include "utils.h"
#include <stdio.h>

int main(void) {
    Hotel desk = initialHotel();
    puts("HotelDesk | Register fictional guests and settle stays.");
    while (!feof(stdin) && !ferror(stdin)) {
        puts("\nHotelDesk  ---------------------------\n1. View All Rooms\n2. "
             "View Available Rooms\n3. Book a Room\n4. View Current "
             "Bookings\n5. Customer Checkout\n6. Occupancy Summary\n7. Exit");
        int choice = number("Choice: ", 1, 7);
        if (!choice || choice == 7)
            break;
        switch (choice) {
        case 1:
            rooms(&desk, 0);
            break;
        case 2:
            rooms(&desk, 1);
            break;
        case 3:
            book(&desk);
            break;
        case 4:
            bookings(&desk);
            break;
        case 5:
            checkout(&desk);
            break;
        case 6:
            occupancySummary(&desk);
            break;
        }
    }
    puts("Session closed.");
    return 0;
}
