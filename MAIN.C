/*
 * Bus and Railway Reservation Management System
 * Beginner-friendly console project in C.
 *
 * Features:
 * - Bus and railway service listings
 * - Passenger and seat booking
 * - Duplicate-seat prevention
 * - Booking ID generation
 * - View all bookings and search by ID
 * - Ticket cancellation and seat release
 * - File storage in bookings.txt
 *
 * This is a college demonstration project using sample data.
 * It is NOT connected to live bus operators or Indian Railways.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BOOKINGS 500
#define NAME_LEN 60
#define PLACE_LEN 40
#define TYPE_LEN 10
#define DATA_FILE "bookings.txt"
#define SEATS_PER_SERVICE 10

typedef struct
{
    int id;
    char type[TYPE_LEN]; /* BUS or TRAIN */
    int serviceId;
    char serviceName[40];
    char passengerName[NAME_LEN];
    int age;
    char source[PLACE_LEN];
    char destination[PLACE_LEN];
    int seatNumber;
    float fare;
    int active; /* 1 = active, 0 = cancelled */
} Booking;

typedef struct
{
    int id;
    char name[40];
    char source[PLACE_LEN];
    char destination[PLACE_LEN];
    float fare;
} Service;

Service buses[] = {
    {101, "Kovai Express Bus", "Coimbatore", "Chennai", 650.0f},
    {102, "Vaigai Travels", "Coimbatore", "Madurai", 400.0f},
    {103, "Salem Roadways", "Coimbatore", "Salem", 350.0f}};

Service trains[] = {
    {201, "Cheran Express", "Coimbatore", "Chennai", 500.0f},
    {202, "Pandian Express", "Coimbatore", "Madurai", 350.0f},
    {203, "Intercity Express", "Coimbatore", "Salem", 250.0f}};

Booking bookings[MAX_BOOKINGS];
int bookingCount = 0;
int nextBookingId = 1001;

/* Read a complete line safely, including spaces. */
void readLine(const char *prompt, char *buffer, int size)
{
    printf("%s", prompt);

    if (fgets(buffer, size, stdin) == NULL)
    {
        buffer[0] = '\0';
        return;
    }

    buffer[strcspn(buffer, "\n")] = '\0';

    /* Remove a remaining newline if the input was longer than the buffer. */
    if (strchr(buffer, '\0') == buffer + size - 1)
    {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF)
        {
            /* discard extra characters */
        }
    }
}

/* Read an integer and reject non-numeric input. */
int readInt(const char *prompt)
{
    char line[100];
    char *end;
    long value;

    while (1)
    {
        readLine(prompt, line, sizeof(line));

        value = strtol(line, &end, 10);
        while (isspace((unsigned char)*end))
        {
            end++;
        }

        if (line[0] != '\0' && *end == '\0')
        {
            return (int)value;
        }

        printf("Please enter a valid whole number.\n");
    }
}

/* Load saved bookings when the program starts. */
void loadBookings(void)
{
    FILE *file = fopen(DATA_FILE, "r");
    char line[400];

    bookingCount = 0;
    nextBookingId = 1001;

    if (file == NULL)
    {
        return; /* First run: the file does not exist yet. */
    }

    while (fgets(line, sizeof(line), file) != NULL &&
           bookingCount < MAX_BOOKINGS)
    {
        Booking b;

        int fields = sscanf(
            line,
            "%d|%9[^|]|%d|%39[^|]|%59[^|]|%d|%39[^|]|%39[^|]|%d|%f|%d",
            &b.id, b.type, &b.serviceId, b.serviceName,
            b.passengerName, &b.age, b.source, b.destination,
            &b.seatNumber, &b.fare, &b.active);

        if (fields == 11)
        {
            bookings[bookingCount++] = b;
            if (b.id >= nextBookingId)
            {
                nextBookingId = b.id + 1;
            }
        }
    }

    fclose(file);
}

/* Save all bookings. Cancelled records are retained in the file. */
void saveBookings(void)
{
    FILE *file = fopen(DATA_FILE, "w");
    int i;

    if (file == NULL)
    {
        printf("Error: Could not save booking data.\n");
        return;
    }

    for (i = 0; i < bookingCount; i++)
    {
        Booking b = bookings[i];

        fprintf(file, "%d|%s|%d|%s|%s|%d|%s|%s|%d|%.2f|%d\n",
                b.id, b.type, b.serviceId, b.serviceName,
                b.passengerName, b.age, b.source, b.destination,
                b.seatNumber, b.fare, b.active);
    }

    fclose(file);
}

int isSeatBooked(const char *type, int serviceId, int seatNumber)
{
    int i;

    for (i = 0; i < bookingCount; i++)
    {
        if (bookings[i].active == 1 &&
            strcmp(bookings[i].type, type) == 0 &&
            bookings[i].serviceId == serviceId &&
            bookings[i].seatNumber == seatNumber)
        {
            return 1;
        }
    }

    return 0;
}

void displayServices(const Service services[], int count, const char *type)
{
    int i;

    printf("\n========== AVAILABLE %s SERVICES ==========\n", type);
    printf("%-8s %-22s %-16s %-16s %s\n",
           "ID", "Service", "From", "To", "Fare");

    for (i = 0; i < count; i++)
    {
        printf("%-8d %-22s %-16s %-16s Rs. %.2f\n",
               services[i].id, services[i].name,
               services[i].source, services[i].destination,
               services[i].fare);
    }
}

void displaySeats(const char *type, int serviceId)
{
    int seat;

    printf("\nSeat status for %s %d:\n", type, serviceId);

    for (seat = 1; seat <= SEATS_PER_SERVICE; seat++)
    {
        if (isSeatBooked(type, serviceId, seat))
        {
            printf("[%2d:Booked] ", seat);
        }
        else
        {
            printf("[%2d:Free]   ", seat);
        }

        if (seat % 5 == 0)
        {
            printf("\n");
        }
    }
    printf("\n");
}

void printTicket(const Booking *b)
{
    printf("\n========================================\n");
    printf("             TICKET DETAILS\n");
    printf("========================================\n");
    printf("Booking ID   : %d\n", b->id);
    printf("Transport    : %s\n", b->type);
    printf("Service      : %s (ID: %d)\n", b->serviceName, b->serviceId);
    printf("Passenger    : %s\n", b->passengerName);
    printf("Age          : %d\n", b->age);
    printf("Route        : %s to %s\n", b->source, b->destination);
    printf("Seat number  : %d\n", b->seatNumber);
    printf("Fare         : Rs. %.2f\n", b->fare);
    printf("Status       : %s\n", b->active ? "CONFIRMED" : "CANCELLED");
    printf("========================================\n");
}

void bookService(const Service services[], int count, const char *type)
{
    int serviceId, serviceIndex = -1, seat, age, i;
    char name[NAME_LEN];
    Booking b;

    if (bookingCount >= MAX_BOOKINGS)
    {
        printf("Booking storage is full. No more bookings can be added.\n");
        return;
    }

    displayServices(services, count, type);
    serviceId = readInt("\nEnter service ID: ");

    for (i = 0; i < count; i++)
    {
        if (services[i].id == serviceId)
        {
            serviceIndex = i;
            break;
        }
    }

    if (serviceIndex == -1)
    {
        printf("Invalid service ID.\n");
        return;
    }

    displaySeats(type, serviceId);

    readLine("Enter passenger name: ", name, sizeof(name));
    if (strlen(name) == 0 || strchr(name, '|') != NULL)
    {
        printf("Name cannot be empty or contain the | character.\n");
        return;
    }

    age = readInt("Enter passenger age: ");
    if (age < 1 || age > 120)
    {
        printf("Please enter an age between 1 and 120.\n");
        return;
    }

    seat = readInt("Choose seat number (1-10): ");
    if (seat < 1 || seat > SEATS_PER_SERVICE)
    {
        printf("Invalid seat number.\n");
        return;
    }

    if (isSeatBooked(type, serviceId, seat))
    {
        printf("Sorry, that seat is already booked. Choose another seat.\n");
        return;
    }

    b.id = nextBookingId++;
    strcpy(b.type, type);
    b.serviceId = services[serviceIndex].id;
    strcpy(b.serviceName, services[serviceIndex].name);
    strcpy(b.passengerName, name);
    b.age = age;
    strcpy(b.source, services[serviceIndex].source);
    strcpy(b.destination, services[serviceIndex].destination);
    b.seatNumber = seat;
    b.fare = services[serviceIndex].fare;
    b.active = 1;

    bookings[bookingCount++] = b;
    saveBookings();

    printf("\nBooking successful!\n");
    printTicket(&b);
}

void viewAllBookings(void)
{
    int i, found = 0;

    printf("\n================ ALL BOOKINGS ================\n");

    if (bookingCount == 0)
    {
        printf("No bookings are available.\n");
        return;
    }

    printf("%-8s %-18s %-8s %-10s %-8s %-12s\n",
           "ID", "Passenger", "Type", "Service", "Seat", "Status");

    for (i = 0; i < bookingCount; i++)
    {
        Booking b = bookings[i];
        printf("%-8d %-18.18s %-8s %-10d %-8d %-12s\n",
               b.id, b.passengerName, b.type, b.serviceId,
               b.seatNumber, b.active ? "Active" : "Cancelled");
        found = 1;
    }

    if (!found)
    {
        printf("No bookings are available.\n");
    }
}

int findBookingIndex(int id)
{
    int i;

    for (i = 0; i < bookingCount; i++)
    {
        if (bookings[i].id == id)
        {
            return i;
        }
    }

    return -1;
}

void searchBooking(void)
{
    int id = readInt("Enter booking ID to search: ");
    int index = findBookingIndex(id);

    if (index == -1)
    {
        printf("Booking ID not found.\n");
    }
    else
    {
        printTicket(&bookings[index]);
    }
}

void cancelBooking(void)
{
    int id = readInt("Enter booking ID to cancel: ");
    int index = findBookingIndex(id);

    if (index == -1)
    {
        printf("Booking ID not found.\n");
        return;
    }

    if (bookings[index].active == 0)
    {
        printf("This booking is already cancelled.\n");
        return;
    }

    printf("\nBooking found for %s.\n", bookings[index].passengerName);
    bookings[index].active = 0;
    saveBookings();

    printf("Ticket cancelled successfully. The seat is now available.\n");
}

void showMainMenu(void)
{
    printf("\n============================================\n");
    printf("   BUS AND RAILWAY RESERVATION SYSTEM\n");
    printf("============================================\n");
    printf("1. Bus Reservation\n");
    printf("2. Railway Reservation\n");
    printf("3. View All Bookings\n");
    printf("4. Search Booking by ID\n");
    printf("5. Cancel Ticket\n");
    printf("6. Exit\n");
    printf("============================================\n");
}

int main(void)
{
    int choice;

    loadBookings();

    printf("Welcome to the Bus and Railway Reservation System!\n");

    do
    {
        showMainMenu();
        choice = readInt("Enter your choice: ");

        switch (choice)
        {
        case 1:
            bookService(buses, sizeof(buses) / sizeof(buses[0]), "BUS");
            break;

        case 2:
            bookService(trains, sizeof(trains) / sizeof(trains[0]), "TRAIN");
            break;

        case 3:
            viewAllBookings();
            break;

        case 4:
            searchBooking();
            break;

        case 5:
            cancelBooking();
            break;

        case 6:
            printf("Thank you for using the reservation system!\n");
            break;

        default:
            printf("Invalid choice. Please select 1 to 6.\n");
        }

    } while (choice != 6);

    return 0;
}
