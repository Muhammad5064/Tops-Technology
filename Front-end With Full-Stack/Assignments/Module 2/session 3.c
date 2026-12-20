
#include <stdio.h>

int main()
{

    int GST_PERCENT = 5;
    printf("Welcome to Kirana Store\n");

    // Task 1: Items
    char code1 = 'A';
    int qty1 = 2;
    float rate1 = 50.50;

    char code2 = 'B';
    int qty2 = 3;
    float rate2 = 25.75;

    char code3 = 'C';
    int qty3 = 5;
    float rate3 = 10.00;

    printf("\nItem 1: %c %d %.2f\n", code1, qty1, rate1);
    printf("Item 2: %c %d %.2f\n", code2, qty2, rate2);
    printf("Item 3: %c %d %.2f\n", code3, qty3, rate3);

    // Task 2: Float and Double
    float a = 1234567.89;
    double b = 1234567.89;

    printf("\nFloat: %.2f\n", a);
    printf("Double: %.2f\n", b);

    // Task 3: Constants
    const float DELIVERY_CHARGE = 20.50;

    printf("\nGST: %d\n", GST_PERCENT);
    printf("Delivery: %.2f\n", DELIVERY_CHARGE);
    printf("Type: %c\n", 'R');
    printf("Message: %s\n", "Thank you");

    // Task 4: Customer Details
    int customer_id = 101;
    float loyalty_points = 125.5;
    char member_class = 'G';
    double discount_rate = 10.50;

    printf("\nCustomer ID: %d\n", customer_id);
    printf("Loyalty Points: %.1f\n", loyalty_points);
    printf("Member Class: %c\n", member_class);
    printf("Discount Rate: %.2f\n", discount_rate);

    return 0;
}
