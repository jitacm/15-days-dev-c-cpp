
#include "parking.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Read one complete field. A long line must not spill into the next prompt. */
static int readText(const char *prompt, char *result, size_t capacity)
{
    char line[256];

    for (;;) {
        printf("%s", prompt);
        fflush(stdout);

        if (!fgets(line, sizeof line, stdin))
            return 0;

        if (!strchr(line, '\n') && !feof(stdin)) {
            int ch;
            do {
                ch = getchar();
            } while (ch != '\n' && ch != EOF);

            puts("Input too long. Try again.");
            continue;
        }

        char *start = line;

        while (isspace((unsigned char)*start))
            start++;

        size_t length = strlen(start);

        while (length > 0 && isspace((unsigned char)start[length - 1]))
            length--;

        if (length == 0) {
            puts("This field cannot be empty.");
        } else if (length >= capacity) {
            printf("Use at most %zu bytes.\n", capacity - 1);
        } else if (strcspn(start, "\t\r") < length) {
            puts("Use spaces instead of tabs or carriage returns.");
        } else {
            memcpy(result, start, length);
            result[length] = '\0';
            return 1;
        }
    }
}

/* All valid choices start at 1, so zero signals the end of input. */
int readChoice(const char *prompt, int maximum)
{
    char line[64];

    while (readText(prompt, line, sizeof line)) {
        char *end;
        long value = strtol(line, &end, 10);

        if (*end == '\0' && value >= 1 && value <= maximum)
            return (int)value;

        printf("Enter a whole number from 1 to %d.\n", maximum);
    }

    return 0;
}

static int readRegistration(char *number, size_t capacity)
{
    while (readText("Registration number: ", number, capacity)) {

        /* Match common variations such as MH 31-AB and mh31ab. */
        size_t count = 0;

        for (size_t i = 0; number[i]; i++) {
            unsigned char ch = (unsigned char)number[i];

            if (ch != ' ' && ch != '-')
                number[count++] = (char)toupper(ch);
        }

        number[count] = '\0';

        if (count > 0)
            return 1;

        puts("Enter a registration number.");
    }

    return 0;
}

int findVehicle(const Vehicle slots[], const char *number)
{
    for (int i = 0; i < MAX_SLOTS; i++) {
        if (slots[i].isOccupied &&
            strcmp(slots[i].vehicleNumber, number) == 0)
            return i;
    }

    return -1;
}

int isSlotAvailable(const Vehicle slots[], int slotNumber)
{
    return slotNumber >= 1 && slotNumber <= MAX_SLOTS &&
           !slots[slotNumber - 1].isOccupied;
}

static int occupiedCount(const Vehicle slots[])
{
    int count = 0;

    for (int i = 0; i < MAX_SLOTS; i++) {
        if (slots[i].isOccupied)
            count++;
    }

    return count;
}

int isParkingFull(const Vehicle slots[])
{
    return occupiedCount(slots) == MAX_SLOTS;
}

void vehicleEntry(Vehicle slots[])
{
    Vehicle vehicle = {0};

    if (isParkingFull(slots)) {
        puts("Parking is full. No slots available.");
        return;
    }

    if (!readRegistration(vehicle.vehicleNumber,
                          sizeof vehicle.vehicleNumber))
        return;

    if (findVehicle(slots, vehicle.vehicleNumber) != -1) {
        puts("This vehicle is already parked.");
        return;
    }

    if (!readText("Owner name: ", vehicle.ownerName,
                  sizeof vehicle.ownerName))
        return;

    int type = readChoice("Vehicle type (1 = Car, 2 = Bike): ", 2);

    if (!type)
        return;

    strcpy(vehicle.vehicleType, type == 1 ? "Car" : "Bike");

    printf("Available slots:");

    for (int slot = 1; slot <= MAX_SLOTS; slot++) {
        if (isSlotAvailable(slots, slot))
            printf(" %02d", slot);
    }

    puts("");

    for (;;) {
        vehicle.slotNumber = readChoice("Choose a slot: ", MAX_SLOTS);

        if (!vehicle.slotNumber)
            return;

        if (isSlotAvailable(slots, vehicle.slotNumber))
            break;

        puts("Slot occupied. Choose another slot.");
    }

    /* Commit only after every field has been validated. */
    vehicle.isOccupied = 1;
    slots[vehicle.slotNumber - 1] = vehicle;

    printf("%s parked in slot %02d.\n",
           vehicle.vehicleNumber, vehicle.slotNumber);
}

void vehicleExit(Vehicle slots[])
{
    char number[sizeof slots[0].vehicleNumber];

    if (!readRegistration(number, sizeof number))
        return;

    int index = findVehicle(slots, number);

    if (index == -1) {
        puts("Vehicle not found.");
        return;
    }

    printf("%s exited. Slot %02d released.\n",
           number, slots[index].slotNumber);

    slots[index] = (Vehicle){0};
}

void displayVehicles(const Vehicle slots[])
{
    if (occupiedCount(slots) == 0) {
        puts("No vehicles are parked.");
        return;
    }

    int width = 18;

    for (int i = 0; i < MAX_SLOTS; i++) {
        int length = (int)strlen(slots[i].ownerName);

        if (length > width)
            width = length;
    }

    puts("\nPARKED VEHICLES");

    printf("Slot  %-19s  %-*s  Type\n",
           "Registration", width, "Owner name");

    for (int i = 0; i < width + 33; i++)
        putchar('-');

    puts("");

    for (int i = 0; i < MAX_SLOTS; i++) {
        const Vehicle *v = &slots[i];

        if (v->isOccupied)
            printf("%02d    %-19s  %-*s  %s\n",
                   v->slotNumber, v->vehicleNumber,
                   width, v->ownerName, v->vehicleType);
    }
}

void checkAvailability(const Vehicle slots[])
{
    int occupied = occupiedCount(slots);

    puts("\n========== PARKING STATUS ==========");
    printf("Total parking slots      : %02d\n", MAX_SLOTS);
    printf("Occupied parking slots   : %02d\n", occupied);
    printf("Available parking slots  : %02d\n",
           MAX_SLOTS - occupied);
    puts("====================================");
}

/* Look up an individual parking slot. */
void lookupSlot(const Vehicle slots[])
{
    int slotNumber = readChoice(
        "Enter parking slot number: ", MAX_SLOTS
    );

    if (slotNumber == 0)
        return;

    const Vehicle *vehicle = &slots[slotNumber - 1];

    puts("\n========== SLOT DETAILS ==========");
    printf("Slot Number : %02d\n", slotNumber);

    if (vehicle->isOccupied) {
        puts("Status      : OCCUPIED");
        printf("Registration: %s\n", vehicle->vehicleNumber);
        printf("Owner Name  : %s\n", vehicle->ownerName);
        printf("Vehicle Type: %s\n", vehicle->vehicleType);
    } else {
        puts("Status      : AVAILABLE");
        puts("This parking slot is currently empty.");
    }

    puts("==================================");
}
