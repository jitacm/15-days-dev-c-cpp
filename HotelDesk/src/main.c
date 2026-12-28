
#include "hotel.h"
#include "utils.h"
#include <stdio.h>
#include <string.h>

int main(void) {
    Hotel desk = initialHotel();

    puts("HotelDesk | Register fictional guests and settle stays.");

    while (!feof(stdin) && !ferror(stdin)) {
        puts("\nHotelDesk  ---------------------------");
        puts("1. View All Rooms");
        puts("2. View Available Rooms");
        puts("3. Book a Room");
        puts("4. View Current Bookings");
        puts("5. Customer Checkout");
        puts("6. Filter Rooms by Category");
        puts("7. Exit");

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

        case 6: {
            char category[20];

            puts("\nAvailable Categories:");
            puts("1. Standard");
            puts("2. Deluxe");
            puts("3. Suite");

            int categoryChoice = number("Select category: ", 1, 3);

            if (!categoryChoice)
                break;

            const char *categories[] = {
                "Standard", "Deluxe", "Suite"
            };

            snprintf(category, sizeof category, "%s",
                     categories[categoryChoice - 1]);

            roomsByCategory(&desk, category);
            break;
        }
        }
    }

    puts("Session closed.");

    return 0;
}
