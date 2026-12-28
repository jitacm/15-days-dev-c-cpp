
#include "hotel.h"
#include "utils.h"
#include <stdio.h>
#include <string.h>

Hotel initialHotel(void) {
    Hotel desk = {0};

    for (int i = 0; i < ROOMS; i++) {
        Room *r = &desk.rooms[i];
        r->number = 101 + i;

        int tier = i < 4 ? 0 : i < 8 ? 1 : 2;

        snprintf(r->type, sizeof r->type, "%s",
                 tier == 0   ? "Standard"
                 : tier == 1 ? "Deluxe"
                             : "Suite");

        r->rate = 1500 + tier * 1000;
    }

    return desk;
}

void rooms(const Hotel *desk, int onlyFree) {
    puts("Room  Category     INR/night  Status");

    int shown = 0;

    for (int i = 0; i < ROOMS; i++) {
        const Room *r = &desk->rooms[i];

        if (onlyFree && r->guest.id)
            continue;

        printf("%-5d %-12s %9d  %s\n",
               r->number, r->type, r->rate,
               r->guest.id ? "Occupied" : "Available");

        shown++;
    }

    if (!shown)
        puts("No available rooms.");
}

void roomsByCategory(const Hotel *desk, const char *category) {
    if (strcmp(category, "Standard") != 0 &&
        strcmp(category, "Deluxe") != 0 &&
        strcmp(category, "Suite") != 0) {
        puts("Invalid category. Choose Standard, Deluxe, or Suite.");
        return;
    }

    int found = 0;

    puts("Room  Category     INR/night  Status");

    for (int i = 0; i < ROOMS; i++) {
        const Room *r = &desk->rooms[i];

        if (strcmp(r->type, category) != 0)
            continue;

        printf("%-5d %-12s %9d  %s\n",
               r->number, r->type, r->rate,
               r->guest.id ? "Occupied" : "Available");

        found++;
    }

    if (!found)
        printf("No rooms found in the %s category.\n", category);
}

static Room *selectRoom(Hotel *desk) {
    int n = number("Room number: ", 1, 9999);

    for (int i = 0; i < ROOMS; i++)
        if (desk->rooms[i].number == n)
            return &desk->rooms[i];

    if (n)
        puts("Unknown room.");

    return NULL;
}

void book(Hotel *desk) {
    Room *r = selectRoom(desk);

    if (!r)
        return;

    if (r->guest.id) {
        puts("Room occupied.");
        return;
    }

    // Build a complete guest record before changing the room.
    Customer guest = {0};

    guest.id = number("Customer ID: ", 1, 999999);

    if (!guest.id)
        return;

    for (int i = 0; i < ROOMS; i++)
        if (desk->rooms[i].guest.id == guest.id) {
            puts("Customer already booked.");
            return;
        }

    if (!readText("Guest name: ", guest.name, sizeof guest.name))
        return;

    for (;;) {
        if (!readText("Contact (7-15 digits): ", guest.contact,
                      sizeof guest.contact))
            return;

        if (strlen(guest.contact) >= 7 &&
            strlen(guest.contact) <= 15 &&
            strspn(guest.contact, "0123456789") == strlen(guest.contact))
            break;

        puts("Invalid contact.");
    }

    guest.nights = number("Nights: ", 1, 365);

    if (!guest.nights)
        return;

    r->guest = guest;

    printf("Booked room %d for %s.\n", r->number, guest.name);
}

void bookings(const Hotel *desk) {
    int found = 0;

    puts("Room  Guest ID  Nights  Guest");

    for (int i = 0; i < ROOMS; i++) {
        const Room *r = &desk->rooms[i];
        const Customer *g = &r->guest;

        if (g->id) {
            printf("%-5d %-9d %-7d %s\n",
                   r->number, g->id, g->nights, g->name);
            found++;
        }
    }

    if (!found)
        puts("No current bookings.");
}

void checkout(Hotel *desk) {
    Room *r = selectRoom(desk);

    if (!r)
        return;

    if (!r->guest.id) {
        puts("Room is already free.");
        return;
    }

    long total = (long)r->rate * r->guest.nights;

    printf("%s | INR %d x %d nights | Total INR %ld\n",
           r->guest.name, r->rate, r->guest.nights, total);

    if (!confirm("Confirm checkout [y/N]: ")) {
        puts("Booking retained.");
        return;
    }

    r->guest = (Customer){0};

    puts("Checkout complete. Room available.");
}
