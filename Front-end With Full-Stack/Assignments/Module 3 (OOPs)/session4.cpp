#include <iostream>
#include <string>
using namespace std;

class Room
{
public:
    int room_no;
    string guest;
    int nights;

    void show() const
    {
        cout << "Room " << room_no << " | Guest: " << guest << " | Nights: " << nights << endl;
    }
};

class StandardRoom : public Room
{
public:
    bool breakfast;
};

class DeluxeRoom : public Room
{
public:
    double ac_charge;

    void showAc() const
    {
        cout << "AC charge: Rs. " << ac_charge << endl;
    }
};

class SuiteRoom : public DeluxeRoom
{
public:
    bool has_lounge;
};

double basic_bill(const Room &r, double rate)
{
    return r.nights * rate;
}

int main()
{
    StandardRoom s;
    s.room_no = 101;
    s.guest = "Ravi";
    s.nights = 2;
    s.breakfast = true;

    DeluxeRoom d;
    d.room_no = 201;
    d.guest = "Sneha";
    d.nights = 3;
    d.ac_charge = 500;

    SuiteRoom su;
    su.room_no = 301;
    su.guest = "Meet";
    su.nights = 1;
    su.ac_charge = 800;
    su.has_lounge = true;

    cout << "--- Standard Room ---" << endl;
    s.show();
    cout << "Breakfast: " << (s.breakfast ? "Yes" : "No") << endl;
    cout << "Bill: Rs. " << basic_bill(s, 1500) << endl;

    cout << "\n--- Deluxe Room ---" << endl;
    d.show();
    d.showAc();
    cout << "Bill: Rs. " << basic_bill(d, 2500) << endl;

    cout << "\n--- Suite Room ---" << endl;
    su.show();   // inherited from Room
    su.showAc(); // inherited from DeluxeRoom
    cout << "Lounge: " << (su.has_lounge ? "Yes" : "No") << endl;
    cout << "Bill: Rs. " << basic_bill(su, 4000) << endl;

    return 0;
}