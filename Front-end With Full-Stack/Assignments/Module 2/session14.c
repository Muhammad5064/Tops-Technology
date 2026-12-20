
#include <stdio.h>

int main()
{
    char t;
    int h, f;

    printf("Enter vehicle type (T/F): ");
    scanf(" %c", &t);

    printf("Enter parked hours: ");
    scanf("%d", &h);

    if (h < 1)
    {
        printf("Invalid hours!\n");
    }
    else if (t == 'T' || t == 't')
    {
        f = (h - 1) * 10;
        printf("Parking Fee = Rs. %d\n", f);
    }
    else if (t == 'F' || t == 'f')
    {
        f = (h - 1) * 30;
        printf("Parking Fee = Rs. %d\n", f);
    }
    else
    {
        printf("Invalid vehicle type!\n");
    }

    return 0;
}
