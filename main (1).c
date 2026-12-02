#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SEATS 40
#define FARE 350

struct Passenger {
    char name[50];
    int age;
    char gender;
    char phone[20];
};

struct Ticket {
    int ticketId;
    int seatNo;
    struct Passenger p;
};

int seatMap[SEATS];
struct Ticket tickets[SEATS];
int nextId = 1001;

void loadData(void);
void saveData(void);
void viewSeats(void);
void bookTicket(void);
void searchTicket(void);
void cancelTicket(void);
void printTicket(struct Ticket *t);
struct Ticket *findTicket(int id);

int main(void)
{
    int choice;

    loadData();

    do {
        printf("\n===== BUS RESERVATION SYSTEM =====\n");
        printf("1. View Seats\n");
        printf("2. Book Ticket\n");
        printf("3. Search Ticket\n");
        printf("4. Cancel Ticket\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\\n");
            return 0;
        }

        switch (choice) {
            case 1:
                viewSeats();
                break;
            case 2:
                bookTicket();
                break;
            case 3:
                searchTicket();
                break;
            case 4:
                cancelTicket();
                break;
            case 5:
                printf("Thank you!\\n");
                break;
            default:
                printf("Invalid choice!\\n");
        }

    } while (choice != 5);

    return 0;
}

void loadData(void)
{
    FILE *fp;
    int i;

    fp = fopen("tickets.dat", "rb");

    if (fp == NULL)
        return;

    if (fread(&nextId, sizeof(int), 1, fp) != 1 ||
        fread(tickets, sizeof(struct Ticket), SEATS, fp) != SEATS) {
        printf("Error reading ticket file.\\n");
        fclose(fp);
        exit(1);
    }

    fclose(fp);

    for (i = 0; i < SEATS; i++)
        seatMap[i] = (tickets[i].ticketId != 0);
}

void saveData(void)
{
    FILE *fp;

    fp = fopen("tickets.dat", "wb");

    if (fp == NULL) {
        printf("Unable to save data!\\n");
        return;
    }

    fwrite(&nextId, sizeof(int), 1, fp);
    fwrite(tickets, sizeof(struct Ticket), SEATS, fp);

    fclose(fp);
}

void viewSeats(void)
{
    int *ptr;
    int seat = 1;

    printf("\\nSeat Map (XX = booked)\\n");

    for (ptr = seatMap; ptr < seatMap + SEATS; ptr++) {
        if (*ptr == 0)
            printf("[%02d] ", seat);
        else
            printf("[XX] ");

        if (seat % 4 == 0)
            printf("\\n");

        seat++;
    }
}

struct Ticket *findTicket(int id)
{
    struct Ticket *t;

    for (t = tickets; t < tickets + SEATS; t++) {
        if (t->ticketId == id)
            return t;
    }

    return NULL;
}

void printTicket(struct Ticket *t)
{
    printf("\\nTicket ID : %d\\n", t->ticketId);
    printf("Seat No   : %d\\n", t->seatNo);
    printf("Name      : %s\\n", t->p.name);
    printf("Age       : %d\\n", t->p.age);
    printf("Gender    : %c\\n", t->p.gender);
    printf("Phone     : %s\\n", t->p.phone);
    printf("Fare      : Rs. %d\\n", FARE);
}

void bookTicket(void)
{
    int seat;
    struct Ticket *t;

    viewSeats();

    printf("\\nEnter seat number: ");

    if (scanf("%d", &seat) != 1 || seat < 1 || seat > SEATS) {
        printf("Invalid seat number!\\n");
        return;
    }

    if (seatMap[seat - 1] == 1) {
        printf("Seat already booked!\\n");
        return;
    }

    t = &tickets[seat - 1];

    printf("Name: ");
    scanf(" %49[^\n]", t->p.name);

    printf("Age: ");
    scanf("%d", &t->p.age);

    printf("Gender (M/F/O): ");
    scanf(" %c", &t->p.gender);

    printf("Phone number: ");
    scanf("%19s", t->p.phone);

    t->ticketId = nextId++;
    t->seatNo = seat;

    seatMap[seat - 1] = 1;

    saveData();

    printf("\\nTicket booked successfully!\\n");
    printTicket(t);
}

void searchTicket(void)
{
    int id;
    struct Ticket *t;

    printf("Enter ticket ID: ");

    if (scanf("%d", &id) != 1) {
        printf("Invalid input!\\n");
        return;
    }

    t = findTicket(id);

    if (t == NULL)
        printf("Ticket not found.\\n");
    else
        printTicket(t);
}

void cancelTicket(void)
{
    int id, confirm;
    struct Ticket *t;

    printf("Enter ticket ID to cancel: ");

    if (scanf("%d", &id) != 1) {
        printf("Invalid input!\\n");
        return;
    }

    t = findTicket(id);

    if (t == NULL) {
        printf("Ticket not found.\\n");
        return;
    }

    printTicket(t);

    printf("\\nConfirm cancel? (1 = Yes, 0 = No): ");
    scanf("%d", &confirm);

    if (confirm == 1) {
        seatMap[t->seatNo - 1] = 0;
        memset(t, 0, sizeof(struct Ticket));
        saveData();

        printf("Ticket cancelled successfully.\\n");
    } else {
        printf("Cancellation stopped.\\n");
    }
}
