#ifndef PARKING_H
#define PARKING_H

#define MAX_SLOTS 20

typedef struct Vehicle {
    char vehicleNumber[20];
    char ownerName[50];
    char vehicleType[15];
    int slotNumber;
    int isOccupied;
} Vehicle;

int readChoice(const char *prompt, int maximum);
void vehicleEntry(Vehicle slots[]);
void vehicleExit(Vehicle slots[]);
void displayVehicles(const Vehicle slots[]);
void checkAvailability(const Vehicle slots[]);
void lookupSlot(const Vehicle slots[]);
int findVehicle(const Vehicle slots[], const char *number);
int isParkingFull(const Vehicle slots[]);
int isSlotAvailable(const Vehicle slots[], int slotNumber);

#endif
