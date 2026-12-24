#include <iostream>
#include <string>
using namespace std;

class Flat
{
private:
    int flatNo;
    string owner;
    int due;

public:
    Flat(int number, string name, int amount)
    {
        flatNo = number;
        owner = name;
        due = amount;
    }

    void show() const
    {
        cout << flatNo << "\t" << owner << "\tRs. " << due << endl;
    }

    bool pay_due(int amount)
    {
        if (amount <= 0 || amount > due)
            return false;
        due -= amount;
        return true;
    }

    bool apply_discount(int amount)
    {
        if (amount <= 0 || amount > due)
            return false;
        due -= amount;
        return true;
    }

    int getDue() const
    {
        return due;
    }
};

int main()
{
    Flat flats[5] = {
        Flat(101, "Ravi", 1500),
        Flat(102, "Sneha", 2000),
        Flat(103, "Meet", 500),
        Flat(104, "Arjun", 3000),
        Flat(105, "Kunal", 1200)};

    cout << "Before:" << endl;
    for (int i = 0; i < 5; i++)
        flats[i].show();

    flats[0].pay_due(500);

    if (!flats[2].apply_discount(999))
        cout << "Discount rejected: more than the due" << endl;

    // flats[2].due = -999;   // compile error: due is private

    cout << "After:" << endl;
    for (int i = 0; i < 5; i++)
        flats[i].show();

    return 0;
}