
#include <iostream>
using namespace std;

// Base Class
class Room
{
private:
    int room_no;
    string guest;
    int nights;

public:
    Room(int r, string g, int n)
    {
        room_no = r;
        guest = g;
        nights = n;
    }

    // Getters
    int get_room_no()
    {
        return room_no;
    }

    string get_guest()
    {
        return guest;
    }

    int get_nights()
    {
        return nights;
    }

    // Setter
    void set_nights(int n)
    {
        if (n < 1)
        {
            cout << "Invalid nights! Old value kept." << endl;
        }
        else
        {
            nights = n;
        }
    }

    void show()
    {
        cout << "Room No: " << get_room_no() << endl;
        cout << "Guest: " << get_guest() << endl;
        cout << "Nights: " << get_nights() << endl;
    }

    // Task 4: Pure Virtual Function
    virtual double tariff() = 0;
};

// Standard Room
class StandardRoom : public Room
{
protected:
    bool breakfast;

public:
    StandardRoom(int r, string g, int n, bool b)
        : Room(r, g, n)
    {
        breakfast = b;
    }

    void set_breakfast(bool b)
    {
        breakfast = b;
    }

    double tariff() override
    {
        return 1500 + (breakfast ? 200 : 0);
    }
};

// Deluxe Room
class DeluxeRoom : public Room
{
protected:
    double ac_charge;

public:
    DeluxeRoom(int r, string g, int n, double ac)
        : Room(r, g, n)
    {
        ac_charge = ac;
    }

    void set_ac_charge(double ac)
    {
        ac_charge = ac;
    }

    double tariff() override
    {
        return 2500 + ac_charge;
    }
};

// Suite Room
class SuiteRoom : public DeluxeRoom
{
protected:
    bool has_lounge;

public:
    SuiteRoom(int r, string g, int n, double ac, bool lounge)
        : DeluxeRoom(r, g, n, ac)
    {
        has_lounge = lounge;
    }

    void set_has_lounge(bool lounge)
    {
        has_lounge = lounge;
    }

    double tariff() override
    {
        return 4000 + (has_lounge ? 500 : 0) + ac_charge;
    }
};

int main()
{

    cout << "----- ROOM DETAILS -----" << endl;

    // Six Room Objects
    StandardRoom s1(101, "Rahul", 2, true);
    StandardRoom s2(102, "Amit", 1, false);

    DeluxeRoom d1(103, "Raj", 2, 500);
    DeluxeRoom d2(104, "Jay", 1, 300);

    SuiteRoom su1(105, "Ram", 2, 500, true);
    SuiteRoom su2(106, "Sam", 1, 300, false);

    // Show room details
    s1.show();
    s2.show();
    d1.show();
    d2.show();
    su1.show();
    su2.show();

    // Test setter
    cout << "\n----- SETTER TEST -----" << endl;

    s1.set_nights(0);
    s1.set_nights(-3);
    cout << "Current Nights: " << s1.get_nights() << endl;

    // Task 3: Accessing private member (TEMPORARY ERROR TEST)
    // Uncomment the following line temporarily to test:
    // cout << s1.nights << endl;

    // Task 4: Room Pointer Array
    cout << "\n----- ROOM TARIFF -----" << endl;

    Room *rooms[6] = {&s1, &s2, &d1, &d2, &su1, &su2};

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
