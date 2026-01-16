#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <iomanip>
#include <limits>
#include "InventoryItem.h"
#include "InventoryManager.h"

using namespace std;

int main()
{
    vector<InventoryItem> inventory;
    string filename = "inventory.txt";
    char saveChoice;

    // Display welcome message
    cout << "========================================\n";
    cout << "   INVENTORY MANAGEMENT SYSTEM v1.0\n";
    cout << "========================================\n";
    cout << "Loading inventory from file...\n";

    // Load existing inventory
    loadFromFile(inventory, filename);

    int choice = 0;

    do
    {
        displayMenu();
        cout << "Enter your choice (1-8): ";

        // Input validation
        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        switch (choice)
        {
        case 1:
            addItem(inventory);
            break;
        case 2:
            removeItem(inventory);
            break;
        case 3:
            displayInventory(inventory);
            break;
        case 4:
            searchItem(inventory);
            break;
        case 5:
            calculateTotalValue(inventory);
            break;
        case 6:
            saveToFile(inventory, filename);
            cout << "Inventory saved successfully!\n";
            break;
        case 7:
            loadFromFile(inventory, filename);
            cout << "Inventory loaded successfully!\n";
            break;
        case 8:
            cout << "\nDo you want to save changes before exiting? (y/n): ";
            cin >> saveChoice;
            if (saveChoice == 'y' || saveChoice == 'Y')
            {
                saveToFile(inventory, filename);
                cout << "Changes saved to file.\n";
            }
            cout << "\nThank you for using Inventory Management System!\n";
            cout << "Goodbye!\n";
            break;
        default:
            cout << "Invalid choice. Please enter a number between 1-8.\n";
        }

        cout << "\nPress Enter to continue...";
        cin.ignore();
        cin.get();

    } while (choice != 8);

    return 0;
}