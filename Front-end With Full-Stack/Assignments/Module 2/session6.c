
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

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            // Fair Chart
        case 1:
        {

            int stops;
            int fare;

            printf("\nStops\tFare\n");

            for (stops = 1; stops <= 20; stops++)
            {

                fare = 10 + (stops - 1) * 4;

                printf("%d\t%d\n", stops, fare);
            }

            break;
        }

            // Task 2: Count Passengers

        case 2:
        {

            int passengers;
            int total = 0;

            printf("\nEnter passengers (0 to stop): ");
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

            // Task 3: Exit

        case 3:

            printf("Thank you! Goodbye.\n");
            break;

            // Task 4: Daily Collection

        case 4:
        {

            int tickets;
            int fare;
            int total = 0;
            int highest = 0;

            printf("\nHow many tickets sold? ");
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

            printf("\nTotal Collection: %d\n", total);
            printf("Highest Fare: %d\n", highest);

            break;
        }

        default:

            printf("Try again\n");
        }

    } while (choice != 3);

    return 0;
}
