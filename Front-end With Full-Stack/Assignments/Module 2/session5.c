
#include <stdio.h>

int main()
{

    char code;
    char member;
    int quantity;

    float rate = 0;
    float subtotal;
    float discount = 0;
    float gst;
    float grand_total;

    printf("Welcome to Kirana Store\n");

    // Task 1 and 2: Take input

    printf("\nEnter item code (A, B, C): ");
    scanf(" %c", &code);

    printf("Enter quantity: ");
    scanf("%d", &quantity);

    // Task 3: Switch case

    switch (code)
    {

    case 'A':
        rate = 45.50;
        printf("Item: Rice\n");
        break;

    case 'B':
        rate = 120.00;
        printf("Item: Dal\n");
        break;

    case 'C':
        rate = 30.25;
        printf("Item: Oil\n");
        break;

    default:
        printf("Invalid item code\n");
        return 0;
    }

    // Calculate subtotal

    subtotal = rate * quantity;

    printf("Subtotal: %.2f\n", subtotal);

    // Task 1: Discount using if-else-if

    if (subtotal <= 200)
    {
        discount = 0;
    }
    else if (subtotal <= 500)
    {
        discount = subtotal * 5 / 100;
    }
    else
    {
        discount = subtotal * 10 / 100;
    }

    printf("Discount: %.2f\n", discount);

    // Task 2: Membership check

    printf("\nMember? (Y/N): ");
    scanf(" %c", &member);

    if (member == 'Y' || member == 'y')
    {

        if (subtotal > 300)
        {
            discount = discount + 10;
        }
    }

    // Apply discount

    subtotal = subtotal - discount;

    // Calculate GST after discount

    gst = subtotal * 5 / 100.0;

    grand_total = subtotal + gst;

    // Final Bill

    printf("\nFINAL BILL\n");

    printf("Final Subtotal: %.2f\n", subtotal);
    printf("Total Discount: %.2f\n", discount);
    printf("GST: %.2f\n", gst);
    printf("Grand Total: %.2f\n", grand_total);

    return 0;
}
