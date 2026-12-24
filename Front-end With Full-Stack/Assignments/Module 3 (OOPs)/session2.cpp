#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

class Flat
{
public:
    int flat_no;
    string owner;
    double due;

    void show();
    void pay_due(double amount);
    void add_fine(double amount);
};

void Flat::show()
{
    cout << "Flat " << flat_no << " | " << owner << " | Due: Rs. " << due << endl;
}

void Flat::pay_due(double amount)
{
    if (amount <= 0)
    {
        cout << "Amount must be more than 0" << endl;
        return;
    }
    if (amount >= due)
        due = 0; // never below 0
    else
        due -= amount;
}

void Flat::add_fine(double amount)
{
    if (amount <= 0)
    {
        cout << "Amount must be more than 0" << endl;
        return;
    }
    due += amount;
}

double readNumber(const char *msg)
{
    double n;
    cout << msg;
    while (!(cin >> n))
    {
        if (cin.eof())
            exit(0);
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Enter a number: ";
    }
    return n;
}

int main()
{
    Flat flats[5];
    string names[5] = {"Ravi", "Sneha", "Meet", "Arjun", "Kunal"};
    double dues[5] = {1500, 2000, 500, 3000, 1200};

    for (int i = 0; i < 5; i++)
    {
        flats[i].flat_no = 101 + i;
        flats[i].owner = names[i];
        flats[i].due = dues[i]; // first-time setup
    }

    double total = 0;
    cout << "--- Register ---" << endl;
    for (int i = 0; i < 5; i++)
    {
        flats[i].show();
        total += flats[i].due;
    }
    cout << "Total outstanding: Rs. " << total << endl;

    while (true)
    {
        double number = readNumber("\nFlat number (101-105, 0 to exit): ");
        if (number == 0)
            break;

        int index = -1;
        for (int i = 0; i < 5; i++)
            if (flats[i].flat_no == number)
                index = i;
        if (index == -1)
        {
            cout << "Flat not found" << endl;
            continue;
        }

        double choice = readNumber("1 Pay due  2 Add fine: ");
        if (choice == 1)
            flats[index].pay_due(readNumber("Amount: "));
        else if (choice == 2)
            flats[index].add_fine(readNumber("Amount: "));
        else
            cout << "Choose 1 or 2" << endl;
        flats[index].show();
    }

    cout << "\n--- Final register ---" << endl;
    for (int i = 0; i < 5; i++)
        flats[i].show();
    return 0;
}