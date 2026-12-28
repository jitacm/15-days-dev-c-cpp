#ifndef HOTEL_H
#define HOTEL_H
#define ROOMS 10
typedef struct {
    int id;
    char name[51];
    char contact[16];
    int nights;
} Customer;
typedef struct {
    int number;
    char type[16];
    int rate;
    Customer guest;
} Room;
typedef struct {
    Room rooms[ROOMS];
} Hotel;
Hotel initialHotel(void);
void rooms(const Hotel *desk, int onlyFree);
void roomsByCategory(const Hotel *desk, const char *category);
void book(Hotel *desk);
void bookings(const Hotel *desk);
void checkout(Hotel *desk);
#endif
