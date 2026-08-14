#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// Structure to represent a vending machine item
struct Item {
    string code;
    string name;
    double price;
    int stock;
};

// Function prototypes
void displayMenu(Item items[], int size);
int findItem(Item items[], int size, string code);
void buyItem(Item items[], int size);

int main() {
    // Initialize the vending machine with items
    const int SIZE = 15; // updated to fit all items
    Item items[SIZE] = {
        {"A1", "Coffee", 1.50, 5},
        {"A2", "Tea", 1.20, 5},
        {"A3", "Hot Chocolate", 1.40, 5},
        {"A4", "Decaf Coffee", 1.10, 5},
        {"A5", "Decaf Tea", 1.00, 5},
        {"B1", "Water", 0.90, 5},
        {"B2", "Juice", 1.10, 5},
        {"B3", "Lucozade", 1.50, 5},
        {"B4", "Energy Drink", 1.70, 5},
        {"B5", "Cold Tea", 1.10, 5},
        {"C1", "Biscuits", 1.00, 5},
        {"C2", "Chocolate", 1.30, 5},
        {"C3", "Energy Bar", 0.70, 5},
        {"C4", "Crisps", 1.10, 5},
        {"C5", "Candies", 1.20, 5}
    };

    char again;
    cout << "======= SMART VENDING MACHINE =======\n";

    do {
        displayMenu(items, SIZE);
        buyItem(items, SIZE);
        cout << "\nWould you like to buy another item? (y/n): ";
        cin >> again;
    } while (tolower(again) == 'y');

    cout << "\nThank you for using the vending machine. Have a great day!\n";
    return 0;
}

// Function to display the vending machine menu
void displayMenu(Item items[], int size) {
    cout << "\nAvailable items:\n";
    cout << left << setw(8) << "Code"
         << setw(15) << "Item"
         << setw(10) << "Price"
         << "Stock\n";
    cout << "-------------------------------------\n";

    for (int i = 0; i < size; i++) {
        cout << left << setw(8) << items[i].code
             << setw(15) << items[i].name
             << "£" << fixed << setprecision(2) << setw(8) << items[i].price
             << items[i].stock << endl;
    }
}

// Function to find item index by code
int findItem(Item items[], int size, string code) {
    for (int i = 0; i < size; i++) {
        if (items[i].code == code)
            return i;
    }
    return -1; // Item not found
}

// Function to handle the buying process
void buyItem(Item items[], int size) {
    string code;
    double money;

    cout << "\nEnter the code of the item you want: ";
    cin >> code;

    int index = findItem(items, size, code);
    if (index == -1) {
        cout << "Invalid code. Please try again.\n";
        return;
    }

    if (items[index].stock <= 0) {
        cout << "Sorry, " << items[index].name << " is out of stock.\n";
        return;
    }

    cout << "You selected " << items[index].name
         << " (£" << items[index].price << ").\nInsert money: £";
    cin >> money;

    if (money < items[index].price) {
        cout << "Not enough money inserted. Returning £" << money << endl;
        return;
    }

    // Dispense item
    items[index].stock--;
    double change = money - items[index].price;

    cout << "\nDispensing " << items[index].name << "..." << endl;
    cout << "Change returned: £" << fixed << setprecision(2) << change << endl;

    // A small intelligent suggestion feature
    if (items[index].name == "Coffee" || items[index].name == "Tea" || items[index].name == "Hot Chocolate") {
        cout << "Suggestion: How about some biscuits or chocolate next time?\n";
    }
}