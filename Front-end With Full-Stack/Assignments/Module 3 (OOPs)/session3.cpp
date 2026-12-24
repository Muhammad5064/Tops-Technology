#include <iostream>
#include <string>
using namespace std;

class Flat
{
public:
    int flat_no;
    string owner;
    double due;

    Flat() : flat_no(0), owner("Vacant"), due(0) {}

    Flat(int no, string name, double amount) : flat_no(no), owner(name), due(amount) {}

    Flat(const Flat &other)
        : flat_no(other.flat_no), owner(other.owner + " (copy)"), due(other.due)
    {
        cout << "Copy constructor called" << endl;
    }

    ~Flat()
    {
        cout << "Flat closed: " << flat_no << endl;
    }

    void show() const
    {
        cout << "Flat " << flat_no << " | " << owner << " | Due: Rs. " << due << endl;
    }
};

void print_receipt(Flat f)
{
    cout << "--- Receipt ---" << endl;
    f.show();
}

int main()
{
    cout << "== Task 1: constructors ==" << endl;
    Flat vacant;
    Flat flat_a(101, "Ravi", 1500);
    vacant.show();
    flat_a.show();

    cout << "\n== Task 2: copy ==" << endl;
    Flat flat_b = flat_a;
    flat_b.due = 900;
    flat_a.show();
    flat_b.show();

    cout << "\n== Task 3: lifecycle ==" << endl;
    cout << "Before outer block" << endl;
    {
        Flat first(201, "Sneha", 800);
        cout << "Before inner block" << endl;
        {
            Flat second(202, "Meet", 1000);
            Flat third(203, "Arjun", 1200);
            cout << "End of inner block" << endl;
        }
        cout << "After inner block" << endl;
    }
    cout << "After outer block" << endl;

    cout << "\n== Task 4: pass by value ==" << endl;
    cout << "Before call" << endl;
    print_receipt(flat_a);
    cout << "After call" << endl;

    cout << "\n== End of main ==" << endl;
    return 0;
}