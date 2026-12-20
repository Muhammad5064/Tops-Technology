
#include <stdio.h>

int main()
{

    int choice;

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

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {

        case 1:
        {

            int stops, fare;

            printf("\nStops\tFare\n");

            for (stops = 1; stops <= 20; stops++)
            {
                fare = 10 + (stops - 1) * 4;
                printf("%d\t%d\n", stops, fare);
            }

            break;
        }

        case 2:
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

            printf("Total passengers: %d\n", total);

            break;
        }

        case 3:

            printf("Thank you! Goodbye.\n");
            break;

        case 4:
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

            break;
        }

            // Task 1 and 2: Bus Seat Map

        case 5:
        {

            int row, seat;

            printf("\n===== BUS SEAT MAP =====\n");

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

            break;
        }

            // Task 3: Fare Triangle

        case 6:
        {

            int row, stop;
            int fare;

            printf("\n===== FARE TRIANGLE =====\n");

            for (row = 1; row <= 6; row++)
            {

                for (stop = 1; stop <= row; stop++)
                {

                    fare = 10 + (stop - 1) * 4;

                    printf("%d ", fare);
                }

                printf("\n");
            }

            break;
        }

            // Task 4: Ticket Border

        case 7:
        {

            int row, col;

            printf("\n");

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

            break;
        }

        default:

            printf("Try again\n");
        }

    } while (choice != 3);

    return 0;
}
