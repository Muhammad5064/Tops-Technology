
#include <iostream>
using namespace std;

// Base Class
class Room
{
public:
    int room_no;
    string guest;
    int nights;

    Room(int r, string g, int n)
    {
        room_no = r;
        guest = g;
        nights = n;
    }

    void show()
    {
        cout << "Room No: " << room_no << endl;
        cout << "Guest: " << guest << endl;
        cout << "Nights: " << nights << endl;
    }

    // Task 1: Function Overloading
    double bill(double rate)
    {
        return nights * rate;
    }

    double bill(double rate, double discount_percent)
    {
        double amount = nights * rate;
        return amount - (amount * discount_percent / 100);
    }

    double bill(double rate, double discount_percent, double gst_percent)
    {
        double amount = bill(rate, discount_percent);
        return amount + (amount * gst_percent / 100);
    }

    // Task 2: Virtual Function
    virtual double tariff()
    {
        return 1000;
    }
};

// Child Class 1
class StandardRoom : public Room
{
public:
    bool breakfast;

    StandardRoom(int r, string g, int n, bool b)
        : Room(r, g, n)
    {
        breakfast = b;
    }

    double tariff() override
    {
        return 1500 + (breakfast ? 200 : 0);
    }
};

// Child Class 2
class DeluxeRoom : public Room
{
public:
    double ac_charge;

    DeluxeRoom(int r, string g, int n, double ac)
        : Room(r, g, n)
    {
        ac_charge = ac;
    }

    double tariff() override
    {
        return 2500 + ac_charge;
    }
};

// Child Class 3
class SuiteRoom : public Room
{
public:
    bool has_lounge;

    SuiteRoom(int r, string g, int n, bool lounge)
        : Room(r, g, n)
    {
        has_lounge = lounge;
    }

    double tariff() override
    {
        return 4000 + (has_lounge ? 500 : 0);
    }
};

int main()
{

    // Task 1: Function Overloading
    Room r1(101, "Rahul", 2);

    cout << "----- BILL OVERLOADING -----" << endl;
    cout << "Normal Bill: " << r1.bill(2000) << endl;
    cout << "Discount Bill: " << r1.bill(2000, 10) << endl;
    cout << "GST Bill: " << r1.bill(2000, 10, 12) << endl;

    // Task 2: Runtime Polymorphism
    cout << "\n----- ROOM TARIFF -----" << endl;

    StandardRoom s1(102, "Amit", 2, true);
    DeluxeRoom d1(103, "Raj", 2, 500);
    SuiteRoom su1(104, "Jay", 2, true);

    cout << "Room Tariff: " << r1.tariff() << endl;
    cout << "Standard Tariff: " << s1.tariff() << endl;
    cout << "Deluxe Tariff: " << d1.tariff() << endl;
    cout << "Suite Tariff: " << su1.tariff() << endl;

    // Task 3: Six Rooms
    cout << "\n----- SIX ROOM INCOME -----" << endl;

    StandardRoom s2(105, "A", 1, true);
    StandardRoom s3(106, "B", 1, false);

    DeluxeRoom d2(107, "C", 1, 500);
    DeluxeRoom d3(108, "D", 1, 300);

    SuiteRoom su2(109, "E", 1, true);
    SuiteRoom su3(110, "F", 1, false);

    Room *rooms[6] = {&s2, &s3, &d2, &d3, &su2, &su3};

    double total = 0;

    for (int i = 0; i < 6; i++)
    {
        double amount = rooms[i]->tariff();

        cout << "Room " << i + 1 << " Tariff: "
             << amount << endl;

        total += amount;
    }

    cout << "Total Daily Income: " << total << endl;

    return 0;
}
