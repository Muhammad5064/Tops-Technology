
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// Item Class
class Item
{
private:
    string name;
    string category;
    double price;
    int quantity;

public:
    // Setters
    void set_name(string n)
    {
        name = n;
    }

    void set_category(string c)
    {
        category = c;
    }

    void set_price(double p)
    {
        price = p;
    }

    void set_quantity(int q)
    {
        quantity = q;
    }

    // Getters
    string get_name()
    {
        return name;
    }

    string get_category()
    {
        return category;
    }

    double get_price()
    {
        return price;
    }

    int get_quantity()
    {
        return quantity;
    }
};

// Inventory Class
class Inventory
{
private:
    Item items[50];
    int count;

public:
    Inventory()
    {
        count = 0;
    }

    // Task 1: Add Item
    void add_item()
    {

        if (count >= 50)
        {
            cout << "Inventory full" << endl;
            return;
        }

        Item item;

        string name, category;
        double price;
        int quantity;

        cout << "Enter item name: ";
        cin >> name;

        cout << "Enter category: ";
        cin >> category;

        cout << "Enter price: ";
        cin >> price;

        cout << "Enter quantity: ";
        cin >> quantity;

        item.set_name(name);
        item.set_category(category);
        item.set_price(price);
        item.set_quantity(quantity);

        items[count] = item;
        count++;

        cout << "Item added successfully!" << endl;
    }

    // Task 1: List Items
    void list_items()
    {

        if (count == 0)
        {
            cout << "Inventory is empty!" << endl;
            return;
        }

        cout << "\n----- INVENTORY LIST -----" << endl;

        for (int i = 0; i < count; i++)
        {

            cout << "\nName: " << items[i].get_name() << endl;
            cout << "Category: " << items[i].get_category() << endl;
            cout << "Price: Rs. " << items[i].get_price() << endl;
            cout << "Quantity: " << items[i].get_quantity() << endl;
        }
    }

    // Task 2: Edit Item
    void edit_item()
    {

        string name;

        cout << "Enter item name to edit: ";
        cin >> name;

        for (int i = 0; i < count; i++)
        {

            if (items[i].get_name() == name)
            {

                double price;
                int quantity;

                cout << "Enter new price: ";
                cin >> price;

                cout << "Enter new quantity: ";
                cin >> quantity;

                items[i].set_price(price);
                items[i].set_quantity(quantity);

                cout << "Item updated successfully!" << endl;
                return;
            }
        }

        cout << "Not found" << endl;
    }

    // Task 2: Delete Item
    void delete_item()
    {

        string name;

        cout << "Enter item name to delete: ";
        cin >> name;

        for (int i = 0; i < count; i++)
        {

            if (items[i].get_name() == name)
            {

                for (int j = i; j < count - 1; j++)
                {
                    items[j] = items[j + 1];
                }

                count--;

                cout << "Item deleted successfully!" << endl;
                return;
            }
        }

        cout << "Not found" << endl;
    }

    // Task 3: Save Data
    void save()
    {

        ofstream file("inventory.txt");

        if (!file.is_open())
        {
            cout << "File opening failed!" << endl;
            return;
        }

        for (int i = 0; i < count; i++)
        {

            file << items[i].get_name() << " "
                 << items[i].get_category() << " "
                 << items[i].get_price() << " "
                 << items[i].get_quantity() << endl;
        }

        file.close();

        cout << "Inventory saved successfully!" << endl;
    }

    // Task 3: Load Data
    void load()
    {

        ifstream file("inventory.txt");

        if (!file)
        {
            cout << "No previous inventory found. Starting empty." << endl;
            return;
        }

        count = 0;

        while (count < 50)
        {

            string name, category;
            double price;
            int quantity;

            if (!(file >> name >> category >> price >> quantity))
            {
                break;
            }

            items[count].set_name(name);
            items[count].set_category(category);
            items[count].set_price(price);
            items[count].set_quantity(quantity);

            count++;
        }

        file.close();

        cout << "Inventory loaded successfully!" << endl;
    }

    // Task 4: Low Stock Report
    void low_stock_report()
    {

        double total = 0;

        cout << "\n----- LOW STOCK REPORT -----" << endl;

        for (int i = 0; i < count; i++)
        {

            total = total +
                    (items[i].get_price() * items[i].get_quantity());

            if (items[i].get_quantity() < 10)
            {

                cout << items[i].get_name()
                     << " - Quantity: "
                     << items[i].get_quantity() << endl;
            }
        }

        cout << "\nTotal Stock Value: Rs. " << total << endl;
    }
};

// Main Function
int main()
{

    Inventory inventory;

    // Load previous data
    inventory.load();

    int choice;

    do
    {

        cout << "\n===== HARDWARE INVENTORY MANAGEMENT =====" << endl;
        cout << "1. Add Item" << endl;
        cout << "2. List Items" << endl;
        cout << "3. Edit Item" << endl;
        cout << "4. Delete Item" << endl;
        cout << "5. Low Stock Report" << endl;
        cout << "6. Exit" << endl;

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice)
        {

        case 1:
            inventory.add_item();
            break;

        case 2:
            inventory.list_items();
            break;

        case 3:
            inventory.edit_item();
            break;

        case 4:
            inventory.delete_item();
            break;

        case 5:
            inventory.low_stock_report();
            break;

        case 6:
            inventory.save();
            cout << "Thank you for using Inventory Management!" << endl;
            break;

        default:
            cout << "Invalid choice!" << endl;
        }

    } while (choice != 6);

    return 0;
}
