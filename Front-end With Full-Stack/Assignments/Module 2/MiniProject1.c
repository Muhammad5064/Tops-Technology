
#include <stdio.h>

#define DAYS 7
#define ITEMS 3

int main()
{
    int sold[DAYS][ITEMS] = {0};
    int price[ITEMS] = {10, 15, 12};

    int choice, day, i, j;
    int revenue, weekly_total = 0;
    int best_day = 0, best_revenue = 0;

    FILE *fp;

    // Load saved sales from file
    fp = fopen("sales.txt", "r");

    if (fp != NULL)
    {
        for (i = 0; i < DAYS; i++)
        {
            for (j = 0; j < ITEMS; j++)
            {
                if (fscanf(fp, "%d", &sold[i][j]) != 1)
                {
                    sold[i][j] = 0;
                }
            }
        }

        fclose(fp);

        printf("Previous sales loaded successfully!\n");
    }
    else
    {
        printf("No previous sales found.\n");
    }

    // Main menu
    do
    {
        printf("\nCHAI SALES TRACKER\n");
        printf("1. Add day's sales\n");
        printf("2. Weekly report\n");
        printf("3. Save\n");
        printf("4. Exit\n");
        printf("5. Bar chart\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        // Option 1: Add sales
        case 1:

            printf("Enter day number (1-7): ");
            scanf("%d", &day);

            if (day < 1 || day > DAYS)
            {
                printf("Invalid day number!\n");
                break;
            }

            printf("Enter Tea quantity: ");
            scanf("%d", &sold[day - 1][0]);

            printf("Enter Coffee quantity: ");
            scanf("%d", &sold[day - 1][1]);

            printf("Enter Samosa quantity: ");
            scanf("%d", &sold[day - 1][2]);

            printf("Sales added successfully!\n");

            break;

        // Option 2: Weekly report
        case 2:

            weekly_total = 0;
            best_revenue = 0;

            printf("\nWEEKLY REPORT\n");

            printf("Day\tTea\tCoffee\tSamosa\tRevenue\n");

            for (i = 0; i < DAYS; i++)
            {
                revenue = 0;

                for (j = 0; j < ITEMS; j++)
                {
                    revenue += sold[i][j] * price[j];
                }

                printf("%d\t%d\t%d\t%d\tRs.%d\n",
                       i + 1,
                       sold[i][0],
                       sold[i][1],
                       sold[i][2],
                       revenue);

                weekly_total += revenue;

                if (revenue > best_revenue)
                {
                    best_revenue = revenue;
                    best_day = i + 1;
                }
            }

            printf("\nWeekly Revenue = Rs.%d\n", weekly_total);
            printf("Best Day = Day %d\n", best_day);

            break;

        // Option 3: Save sales
        case 3:

            fp = fopen("sales.txt", "w");

            if (fp == NULL)
            {
                printf("Unable to save file!\n");
                break;
            }

            for (i = 0; i < DAYS; i++)
            {
                for (j = 0; j < ITEMS; j++)
                {
                    fprintf(fp, "%d ", sold[i][j]);
                }

                fprintf(fp, "\n");
            }

            fclose(fp);

            printf("Sales saved successfully!\n");

            break;

        // Option 4: Exit
        case 4:

            printf("Thank you! Program closed.\n");

            break;

        // Option 5: Bar chart
        case 5:

            printf("\nSALES BAR CHART\n");

            for (i = 0; i < DAYS; i++)
            {
                revenue = 0;

                for (j = 0; j < ITEMS; j++)
                {
                    revenue += sold[i][j] * price[j];
                }

                printf("Day %d: ", i + 1);

                for (j = 0; j < revenue / 20; j++)
                {
                    printf("*");
                }

                printf(" Rs.%d\n", revenue);
            }

            break;

        default:

            printf("Invalid choice!\n");
        }

    } while (choice != 4);

    return 0;
}
