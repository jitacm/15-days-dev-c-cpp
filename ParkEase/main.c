#include <stdio.h>
#include "parking.h"

static void displayMenu(void)
{
    puts("\n=========================================");
    puts("                PARKEASE");
    puts("        Parking Management System");
    puts("=========================================");
    puts("1. Vehicle Entry");
    puts("2. Vehicle Exit");
    puts("3. Display Parked Vehicles");
    puts("4. Check Parking Availability");
    puts("5. Lookup Individual Parking Slot");
    puts("6. Exit Application");
    puts("=========================================");
}

int main(void)
{
    Vehicle slots[MAX_SLOTS] = {0};

    while (!feof(stdin) && !ferror(stdin)) {
        displayMenu();
        int choice = readChoice("Enter your choice: ", 6);
        if (choice == 0 || choice == 6)
            break;

        switch (choice) {
            case 1: vehicleEntry(slots); break;
            case 2: vehicleExit(slots); break;
            case 3: displayVehicles(slots); break;
            case 4: checkAvailability(slots); break;
            case 5: lookupSlot(slots); break;
        }
    }

    puts("\nParkEase closed. Goodbye!");
    return 0;
}
