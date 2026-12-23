#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define OFF_PEAK 800
#define PEAK 1200
#define WEEKEND 200
#define DISCOUNT 0.10
#define CANCEL_FEE 0.20
#define MAX 500
#define FILE_NAME "bookings.txt"

struct Booking
{
    int id, day, start, hours, active;
    char name[30];
    char phone[11];
    double payable;
};

struct Booking list[MAX];
int count = 0, nextId = 101;
int board[7][12]; /* 0 = free, otherwise booking ID */
const char *days[7] = {"Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"};

void readWord(const char *msg, char *out, int size)
{
    char line[100];
    printf("%s", msg);
    if (fgets(line, sizeof line, stdin) == NULL)
        exit(0);
    line[strcspn(line, "\r\n")] = '\0';
    if (strlen(line) == 0 || strlen(line) >= (size_t)size || strchr(line, ' '))
        out[0] = '\0';
    else
        strcpy(out, line);
}

int readNumber(const char *msg, const char *what, int min, int max)
{
    char text[20], extra;
    int n;
    while (1)
    {
        readWord(msg, text, sizeof text);
        if (sscanf(text, "%d%c", &n, &extra) == 1 && n >= min && n <= max)
            return n;
        printf("%s must be %d to %d\n", what, min, max);
    }
}

int validPhone(const char *p)
{
    int i;
    if (strlen(p) != 10)
        return 0;
    for (i = 0; i < 10; i++)
        if (p[i] < '0' || p[i] > '9')
            return 0;
    return 1;
}

void mark(const struct Booking *b, int value)
{
    int i;
    for (i = 0; i < b->hours; i++)
        board[b->day - 1][b->start - 1 + i] = value;
}

void weekBoard(void)
{
    int d, s;
    printf("\nDay ");
    for (s = 1; s <= 12; s++)
        printf("%5d", s);
    printf("\n");
    for (d = 0; d < 7; d++)
    {
        printf("%-4s", days[d]);
        for (s = 0; s < 12; s++)
        {
            if (board[d][s])
                printf("%5d", board[d][s]);
            else
                printf("   --");
        }
        printf("\n");
    }
}

void newBooking(void)
{
    struct Booking b;
    int i, slot;
    double amount = 0, discount = 0;

    b.day = readNumber("Day (1=Mon ... 7=Sun): ", "Day", 1, 7);
    b.start = readNumber("Start slot (1-12): ", "Slot", 1, 12);
    b.hours = readNumber("Hours (1-3): ", "Hours", 1, 3);
    while (1)
    {
        readWord("Name (no spaces): ", b.name, sizeof b.name);
        if (b.name[0])
            break;
        printf("Enter one word, up to 29 letters\n");
    }
    while (1)
    {
        readWord("Phone (10 digits): ", b.phone, sizeof b.phone);
        if (validPhone(b.phone))
            break;
        printf("Phone must be exactly 10 digits\n");
    }

    if (b.start + b.hours - 1 > 12)
    {
        printf("Rejected: booking would end after midnight\n");
        return;
    }
    for (i = 0; i < b.hours; i++)
    {
        slot = b.start + i;
        if (board[b.day - 1][slot - 1])
        {
            printf("Rejected: %s slot %d is taken by booking %d\n",
                   days[b.day - 1], slot, board[b.day - 1][slot - 1]);
            return;
        }
    }
    if (count == MAX)
    {
        printf("Rejected: booking list is full\n");
        return;
    }

    for (i = 0; i < b.hours; i++)
    {
        slot = b.start + i;
        amount += (slot <= 6) ? OFF_PEAK : PEAK;
        if (b.day >= 6)
            amount += WEEKEND;
    }
    if (b.hours == 3)
        discount = amount * DISCOUNT;

    b.payable = amount - discount;
    b.id = nextId++;
    b.active = 1;
    list[count++] = b;
    mark(&b, b.id);

    printf("\n----- RECEIPT -----\n");
    printf("Booking ID : %d\nName       : %s\nPhone      : %s\n", b.id, b.name, b.phone);
    printf("Day        : %s\nSlots      : %d-%d\n", days[b.day - 1], b.start, b.start + b.hours - 1);
    printf("Amount     : Rs. %.2f\nDiscount   : Rs. %.2f\nPayable    : Rs. %.2f\n",
           amount, discount, b.payable);
}

void cancelBooking(void)
{
    char text[20];
    int id, i;
    readWord("Booking ID: ", text, sizeof text);
    id = atoi(text);
    for (i = 0; i < count; i++)
    {
        if (list[i].id == id && list[i].active)
        {
            list[i].active = 0;
            mark(&list[i], 0);
            printf("Cancelled %d. Fee: Rs. %.2f, Refund: Rs. %.2f\n", id,
                   list[i].payable * CANCEL_FEE, list[i].payable * (1 - CANCEL_FEE));
            return;
        }
    }
    printf("No active booking with that ID\n");
}

void searchBooking(void)
{
    char key[30];
    int i, found = 0;
    readWord("Name or phone: ", key, sizeof key);
    for (i = 0; i < count; i++)
    {
        struct Booking *b = &list[i];
        if (b->active && (strcmp(b->name, key) == 0 || strcmp(b->phone, key) == 0))
        {
            printf("%d  %s  %s  slots %d-%d  Rs. %.2f\n", b->id, b->name, days[b->day - 1],
                   b->start, b->start + b->hours - 1, b->payable);
            found = 1;
        }
    }
    if (!found)
        printf("No booking found\n");
}

void dayReport(void)
{
    int day = readNumber("Day (1-7): ", "Day", 1, 7);
    int s, i, booked = 0;
    double total = 0;
    printf("\n--- Report for %s ---\n", days[day - 1]);
    for (s = 1; s <= 12; s++)
    {
        for (i = 0; i < count; i++)
        {
            struct Booking *b = &list[i];
            if (b->active && b->day == day && b->start == s)
            {
                printf("%d  %s  slots %d-%d  Rs. %.2f\n", b->id, b->name,
                       s, s + b->hours - 1, b->payable);
                booked += b->hours;
                total += b->payable;
            }
        }
    }
    printf("Booked: %d of 12 (%.1f%%)\nCollection: Rs. %.2f\n", booked, booked * 100.0 / 12, total);
}

void saveData(void)
{
    int i;
    FILE *f = fopen(FILE_NAME, "w");
    if (f == NULL)
    {
        printf("Could not save!\n");
        return;
    }
    for (i = 0; i < count; i++)
        fprintf(f, "%d %d %d %d %d %s %s %.2f\n", list[i].id, list[i].day, list[i].start,
                list[i].hours, list[i].active, list[i].name, list[i].phone, list[i].payable);
    fclose(f);
    printf("Saved. Bye!\n");
}

void loadData(void)
{
    struct Booking b;
    FILE *f = fopen(FILE_NAME, "r");
    if (f == NULL)
        return; /* first run: empty week */
    while (count < MAX && fscanf(f, "%d %d %d %d %d %29s %10s %lf", &b.id, &b.day, &b.start,
                                 &b.hours, &b.active, b.name, b.phone, &b.payable) == 8)
    {
        list[count++] = b;
        if (b.active)
            mark(&b, b.id);
        if (b.id >= nextId)
            nextId = b.id + 1;
    }
    fclose(f);
}

int main(void)
{
    int choice;
    loadData();
    do
    {
        printf("\n1 Week board\n2 New booking\n3 Cancel booking\n4 Search booking\n5 Day report\n6 Save & Exit\n");
        choice = readNumber("Choice: ", "Menu choice", 1, 6);
        switch (choice)
        {
        case 1:
            weekBoard();
            break;
        case 2:
            newBooking();
            break;
        case 3:
            cancelBooking();
            break;
        case 4:
            searchBooking();
            break;
        case 5:
            dayReport();
            break;
        case 6:
            saveData();
            break;
        }
    } while (choice != 6);
    return 0;
}