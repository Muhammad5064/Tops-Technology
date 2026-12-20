
#include <stdio.h>
#include <string.h>

void swap_ints(int *a, int *b)
{
    int temp;
    temp = *a;
    *a = *b;
    *b = temp;
}

void find_most_overdue(int *days, int count, int *position)
{
    int i;

    *position = 0;

    for (i = 1; i < count; i++)
    {
        if (*(days + i) > *(days + *position))
        {
            *position = i;
        }
    }
}

int main()
{
    // Book titles
    char books[8][30] = {
        "C_Programming",
        "Java_Basics",
        "Python_Guide",
        "Web_Development",
        "Data_Structures",
        "Database_System",
        "Operating_System",
        "Computer_Network"};

    // Task 1: Fine days
    int fine_days[8] = {2, 5, 3, 7, 1, 4, 6, 8};

    int *p = fine_days;
    int total = 0;
    int i;

    printf("BOOK LIBRARY\n");

    // Print overdue days using pointer arithmetic
    printf("\nOverdue Days:\n");

    for (i = 0; i < 8; i++)
    {
        printf("%s = %d days\n", books[i], *(p + i));

        total = total + *(p + i);
    }

    printf("\nTotal Fine = Rs. %d\n", total * 2);

    // Task 2: Pointer
    int books_issued = 5;
    int *ptr = &books_issued;

    printf("\nPOINTER DEMO\n");

    printf("Original Value = %d\n", books_issued);
    printf("Address = %p\n", (void *)ptr);
    printf("Value through Pointer = %d\n", *ptr);

    *ptr = 6;

    printf("Updated Value = %d\n", books_issued);

    // Task 3: Swap first and last values
    printf("\nBEFORE SWAPPING\n");

    for (i = 0; i < 8; i++)
    {
        printf("%d ", fine_days[i]);
    }

    swap_ints(&fine_days[0], &fine_days[7]);

    printf("\nAFTER SWAPPING\n");

    for (i = 0; i < 8; i++)
    {
        printf("%d ", fine_days[i]);
    }

    // Task 4: Find most overdue book
    int position;

    find_most_overdue(fine_days, 8, &position);

    printf("\nMOST OVERDUE BOOK\n");

    printf("Book Name = %s\n", books[position]);
    printf("Overdue Days = %d\n", fine_days[position]);

    return 0;
}
