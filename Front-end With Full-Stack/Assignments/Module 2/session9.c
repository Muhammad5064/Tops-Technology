
#include <stdio.h>

#define MONTHS 12

int main()
{

    // Task 1: Monthly electricity units

    int units[MONTHS] = {
        120, 250, 310, 180,
        420, 290, 350, 160,
        390, 270, 440, 200};

    int total = 0;
    float average;

    printf("MONTHLY ELECTRICITY UNITS\n");

    for (int i = 0; i < MONTHS; i++)
    {

        printf("Month %d: %d units\n", i + 1, units[i]);

        total = total + units[i];
    }

    average = total / (float)MONTHS;

    printf("\nYearly Total: %d\n", total);
    printf("Average: %.2f\n", average);

    // Task 2: Highest, Lowest and Above 300

    int highest = units[0];
    int lowest = units[0];

    int high_month = 1;
    int low_month = 1;

    int count = 0;

    for (int i = 0; i < MONTHS; i++)
    {

        if (units[i] > highest)
        {
            highest = units[i];
            high_month = i + 1;
        }

        if (units[i] < lowest)
        {
            lowest = units[i];
            low_month = i + 1;
        }

        if (units[i] > 300)
        {
            count++;
        }
    }

    printf("\nHighest: Month %d = %d units\n", high_month, highest);
    printf("Lowest: Month %d = %d units\n", low_month, lowest);
    printf("Months above 300 units: %d\n", count);

    // Task 3: Three Household Readings

    int society[3][MONTHS] = {

        {100, 120, 150, 180, 200, 220, 250, 280, 310, 330, 350, 400},

        {90, 110, 130, 160, 190, 210, 240, 270, 300, 320, 340, 380},

        {80, 100, 140, 170, 210, 230, 260, 290, 320, 340, 360, 420}

    };

    printf("\nSOCIETY ELECTRICITY TABLE\n");

    for (int row = 0; row < 3; row++)
    {

        int row_total = 0;

        printf("House %d: ", row + 1);

        for (int col = 0; col < MONTHS; col++)
        {

            printf("%d ", society[row][col]);

            row_total = row_total + society[row][col];
        }

        printf("| Total = %d\n", row_total);
    }

    // Task 4: Total units of each month

    int month_total;
    int highest_month_total = 0;
    int highest_month = 1;

    printf("\nMONTHLY SOCIETY TOTAL\n");

    for (int col = 0; col < MONTHS; col++)
    {

        month_total = 0;

        for (int row = 0; row < 3; row++)
        {

            month_total = month_total + society[row][col];
        }

        printf("Month %d: %d units\n", col + 1, month_total);

        if (month_total > highest_month_total)
        {

            highest_month_total = month_total;
            highest_month = col + 1;
        }
    }

    printf("\nHighest Society Usage: Month %d\n", highest_month);
    printf("Total Units: %d\n", highest_month_total);

    return 0;
}

/*
Hand calculation:

January = 100 + 90 + 80 = 270 units

December = 400 + 380 + 420 = 1200 units

December has the highest society usage.
*/
