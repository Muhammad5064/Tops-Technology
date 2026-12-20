
#include <stdio.h>

// Function declarations (Prototypes)

int fare_for(int stops);

void show_fare_chart(void);
void count_passengers(void);
void daily_collection(void);
void show_seat_map(void);
void show_fare_ladder(void);
void print_ticket_border(void);

void print_discounted(int fare);

int highest_of_three(int a, int b, int c);

int main()
{

    int choice;

    // Task 3: Pass by value

    int fare = 86;

    print_discounted(fare);

    printf("Main Fare: %d\n", fare);

    // Menu

    do
    {

        printf("\nBUS MENU\n");
        printf("1. Fare Chart\n");
        printf("2. Count Passengers\n");
        printf("3. Exit\n");
        printf("4. Daily Collection\n");
        printf("5. Bus Seat Map\n");
        printf("6. Fare Triangle\n");
        printf("7. Ticket Border\n");
        printf("8. Highest of Three Fares\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {

        case 1:
            show_fare_chart();
            break;

        case 2:
            count_passengers();
            break;

        case 3:
            printf("Thank you! Goodbye.\n");
            break;

        case 4:
            daily_collection();
            break;

        case 5:
            show_seat_map();
            break;

        case 6:
            show_fare_ladder();
            break;

        case 7:
            print_ticket_border();
            break;

        case 8:
        {

            int a, b, c, highest;

            printf("Enter three fares: ");
            scanf("%d %d %d", &a, &b, &c);

            highest = highest_of_three(a, b, c);

            printf("Highest Fare: %d\n", highest);

            break;
        }

        default:
            printf("Try again\n");
        }

    } while (choice != 3);

    return 0;
}

// Task 1: Fare Function

int fare_for(int stops)
{

    return 10 + (stops - 1) * 4;
}

// Task 2: Fare Chart

void show_fare_chart(void)
{

    int stops;

    printf("\nStops\tFare\n");

    for (stops = 1; stops <= 20; stops++)
    {

        printf("%d\t%d\n", stops, fare_for(stops));
    }
}

// Task 2: Count Passengers

void count_passengers(void)
{

    int passengers;
    int total = 0;

    printf("Enter passengers (0 to stop): ");
    scanf("%d", &passengers);

    while (passengers != 0)
    {

        total = total + passengers;

        printf("Enter passengers (0 to stop): ");
        scanf("%d", &passengers);
    }

    printf("Total Passengers: %d\n", total);
}

// Task 2: Daily Collection

void daily_collection(void)
{

    int tickets, fare;
    int total = 0;
    int highest = 0;

    printf("How many tickets sold? ");
    scanf("%d", &tickets);

    for (int i = 1; i <= tickets; i++)
    {

        printf("Enter ticket fare: ");
        scanf("%d", &fare);

        total = total + fare;

        if (fare > highest)
        {
            highest = fare;
        }
    }

    printf("Total Collection: %d\n", total);
    printf("Highest Fare: %d\n", highest);
}

// Task 2: Bus Seat Map

void show_seat_map(void)
{

    int row, seat;

    for (row = 1; row <= 10; row++)
    {

        for (seat = 1; seat <= 4; seat++)
        {

            if ((row == 1 && seat == 2) ||
                (row == 3 && seat == 3) ||
                (row == 5 && seat == 1) ||
                (row == 10 && seat == 4))
            {

                printf("XX");
            }
            else
            {
                printf("%d%c", row, 'A' + seat - 1);
            }

            if (seat == 2)
            {
                printf("    ");
            }
            else
            {
                printf("  ");
            }
        }

        printf("\n");
    }
}

// Task 2: Fare Ladder

void show_fare_ladder(void)
{

    int row, stop;

    for (row = 1; row <= 6; row++)
    {

        for (stop = 1; stop <= row; stop++)
        {

            printf("%d ", fare_for(stop));
        }

        printf("\n");
    }
}

// Task 2: Ticket Border

void print_ticket_border(void)
{

    int row, col;

    for (row = 1; row <= 5; row++)
    {

        for (col = 1; col <= 24; col++)
        {

            if (row == 1 || row == 5 ||
                col == 1 || col == 24)
            {

                printf("#");
            }
            else
            {
                printf(" ");
            }
        }

        printf("\n");
    }
}

// Task 3: Pass by Value

void print_discounted(int fare)
{

    fare = fare * 75 / 100;

    printf("Discounted Fare: %d\n", fare);
}

// Task 4: Highest of Three

int highest_of_three(int a, int b, int c)
{

    if (a >= b && a >= c)
    {
        return a;
    }

    if (b >= a && b >= c)
    {
        return b;
    }

    return c;
}
