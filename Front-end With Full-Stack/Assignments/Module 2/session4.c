
#include <stdio.h>

int main()
{
    int GST_PERCENT = 5;
    printf("Welcome to Kirana Store\n");

    // Task 1: Calculate Bill

    int quantity1 = 2;
    int quantity2 = 1;
    int quantity3 = 3;

    float rate1 = 45.50;
    float rate2 = 120.00;
    float rate3 = 30.25;

    float total1 = quantity1 * rate1;
    float total2 = quantity2 * rate2;
    float total3 = quantity3 * rate3;

    float subtotal = total1 + total2 + total3;

    float gst = subtotal * GST_PERCENT / 100.0;

    float grand_total = subtotal + gst;

    printf("\nItem 1 Total: %.2f\n", total1);
    printf("Item 2 Total: %.2f\n", total2);
    printf("Item 3 Total: %.2f\n", total3);

    printf("Subtotal: %.2f\n", subtotal);
    printf("GST: %.2f\n", gst);
    printf("Grand Total: %.2f\n", grand_total);

    // Task 2: Change Calculator

    int cash = 500;

    int change = cash - (int)grand_total;

    int notes100 = change / 100;
    int remaining = change % 100;

    int notes50 = remaining / 50;
    remaining = remaining % 50;

    int coins10 = remaining / 10;

    printf("\nChange: %d\n", change);
    printf("100 Notes: %d\n", notes100);
    printf("50 Notes: %d\n", notes50);
    printf("10 Coins: %d\n", coins10);

    // Task 3: Logical Operators

    int free_delivery = subtotal > 250 || cash >= grand_total && quantity1 >= 3;

    int free_delivery2 = (subtotal > 250 || cash >= grand_total) && quantity1 >= 3;

    printf("\nFree Delivery: %d\n", free_delivery);
    printf("Free Delivery 2: %d\n", free_delivery2);

    // Task 4: Increment and Decrement

    int bill_no = 100;

    printf("\nBill Number: %d\n", bill_no++);
    printf("Bill Number: %d\n", ++bill_no);

    int stock1 = 20;

    stock1 -= quantity1;
    printf("Stock: %d\n", stock1);

    stock1--;
    printf("Stock: %d\n", stock1);

    return 0;
}
