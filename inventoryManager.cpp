#include "InventoryManager.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <cctype>
#include <limits>
#include <string>

using namespace std;

// Display main menu
void displayMenu()
{
    cout << "\n========================================\n";
    cout << "     INVENTORY MANAGEMENT SYSTEM\n";
    cout << "========================================\n";
    cout << "1. Add New Item\n";
    cout << "2. Remove Item\n";
    cout << "3. Display All Items\n";
    cout << "4. Search for Item\n";
    cout << "5. Calculate Total Inventory Value\n";
    cout << "6. Save Inventory to File\n";
    cout << "7. Load Inventory from File\n";
    cout << "8. Exit\n";
    cout << "========================================\n";
}

// Display all inventory items
void displayInventory(const vector<InventoryItem> &inventory)
{
    cout << "\n========================================\n";
    cout << "          CURRENT INVENTORY\n";
    cout << "========================================\n";

    if (inventory.empty())
    {
        cout << " No items in inventory. Use 'Add New Item' to add items.\n";
        return;
    }

    // Display summary
    int totalItems = 0;
    float totalValue = 0.0f;

    for (const auto &item : inventory)
    {
        totalItems += item.getQuantity();
        totalValue += item.calculateItemValue();
    }

    cout << "SUMMARY:\n";
    cout << "   • Unique Items: " << inventory.size() << "\n";
    cout << "   • Total Units: " << totalItems << "\n";
    cout << "   • Total Value: $" << fixed << setprecision(2) << totalValue << "\n";
    cout << "----------------------------------------\n\n";

    // Display table header
    cout << left << setw(4) << "No."
         << setw(30) << "Item Name"
         << setw(15) << "Quantity"
         << setw(20) << "Unit Price"
         << setw(20) << "Total Value" << endl;
    cout << string(78, '-') << endl;

    // Display each item
    for (size_t i = 0; i < inventory.size(); i++)
    {
        const InventoryItem &item = inventory[i];
        cout << left << setw(4) << i + 1
             << setw(25) << (item.getName().length() > 24 ? item.getName().substr(0, 22) + ".." : item.getName())
             << setw(15) << item.getQuantity()
             << "$" << right << setw(14) << fixed << setprecision(2) << item.getPrice()
             << right << setw(20) << "$" << fixed << setprecision(2) << item.calculateItemValue()
             << endl;
    }

    cout << string(78, '-') << endl;
}

// Add a new item to inventory
void addItem(vector<InventoryItem> &inventory)
{
    string name;
    int quantity;
    float price;

    cout << "\n--- Add New Item ---\n";

    cout << "Enter item name: ";
    cin.ignore();
    getline(cin, name);

    // Input validation for quantity
    while (true)
    {
        cout << "Enter quantity: ";
        if (cin >> quantity && quantity >= 0)
        {
            break;
        }
        else
        {
            cout << "Invalid input. Please enter a non-negative integer.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    // Input validation for price
    while (true)
    {
        cout << "Enter price per unit: $";
        if (cin >> price && price >= 0)
        {
            break;
        }
        else
        {
            cout << "Invalid input. Please enter a non-negative number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    // Create new item and add to inventory
    InventoryItem newItem(name, quantity, price);
    inventory.push_back(newItem);

    cout << "\n Item added successfully!\n";
    cout << "Item: " << name << ", Quantity: " << quantity
         << ", Price: $" << fixed << setprecision(2) << price
         << ", Total: $" << newItem.calculateItemValue() << endl;
}

// Main remove item function
void removeItem(vector<InventoryItem> &inventory)
{
    if (inventory.empty())
    {
        cout << "\n Inventory is empty. Nothing to remove.\n";
        return;
    }

    cout << "\n=== REMOVE ITEM ===\n";
    cout << "1. Remove by index number\n";
    cout << "2. Remove by item name\n";
    cout << "3. Remove all items\n";
    cout << "4. Cancel and return to menu\n";
    cout << "Choose an option (1-4): ";

    int choice;
    cin >> choice;

    switch (choice)
    {
    case 1:
        removeByIndex(inventory);
        break;
    case 2:
        removeByName(inventory);
        break;
    case 3:
        removeAllItems(inventory);
        break;
    case 4:
        cout << "Operation canceled.\n";
        break;
    default:
        cout << "Invalid choice.\n";
    }
}

// Remove item by index
void removeByIndex(vector<InventoryItem> &inventory)
{
    displayInventory(inventory);

    int index;
    cout << "\nEnter the index number of the item to remove (1-" << inventory.size() << "): ";
    cin >> index;

    if (index < 1 || index > (int)inventory.size())
    {
        cout << " Invalid index.\n";
        return;
    }

    // Confirmation
    InventoryItem &item = inventory[index - 1];
    cout << "Remove '" << item.getName() << "'? (y/n): ";

    char confirm;
    cin >> confirm;

    if (confirm == 'y' || confirm == 'Y')
    {
        inventory.erase(inventory.begin() + (index - 1));
        cout << " Item removed.\n";
    }
    else
    {
        cout << "Operation canceled.\n";
    }
}

// Remove item by name (case-insensitive, partial match)
void removeByName(vector<InventoryItem> &inventory)
{
    string searchName;
    cout << "Enter item name (or part of name) to search: ";
    cin.ignore();
    getline(cin, searchName);

    string searchLower = toLower(searchName);
    vector<int> matchingIndices;

    // Find all matching items
    for (size_t i = 0; i < inventory.size(); i++)
    {
        string itemNameLower = toLower(inventory[i].getName());
        if (itemNameLower.find(searchLower) != string::npos)
        {
            matchingIndices.push_back(i);
        }
    }

    if (matchingIndices.empty())
    {
        cout << " No items found matching '" << searchName << "'.\n";
        return;
    }

    // Display matching items
    cout << "\nFound " << matchingIndices.size() << " matching item(s):\n";
    for (size_t i = 0; i < matchingIndices.size(); i++)
    {
        int idx = matchingIndices[i];
        cout << i + 1 << ". " << inventory[idx].getName()
             << " (Index: " << idx + 1 << ")\n";
    }

    // Let user choose which item to remove
    cout << "\nEnter the number of the item to remove (or 0 to cancel): ";
    int choice;
    cin >> choice;

    if (choice == 0)
    {
        cout << "Operation canceled.\n";
        return;
    }

    if (choice < 1 || choice > (int)matchingIndices.size())
    {
        cout << " Invalid choice.\n";
        return;
    }

    int actualIndex = matchingIndices[choice - 1];
    inventory.erase(inventory.begin() + actualIndex);
    cout << " Item removed.\n";
}

// Remove all items
void removeAllItems(vector<InventoryItem> &inventory)
{
    cout << "\n  WARNING: This will remove ALL items from inventory!\n";
    cout << "Total items to be removed: " << inventory.size() << "\n";

    char confirm;
    cout << "Do you want to continue? (y/n): ";
    cin >> confirm;

    if (confirm == 'y' || confirm == 'Y')
    {
        inventory.clear();
        cout << " All items removed. Inventory is now empty.\n";
    }
    else
    {
        cout << " Operation canceled.\n";
    }
}

// Main search function
void searchItem(const vector<InventoryItem> &inventory)
{
    if (inventory.empty())
    {
        cout << "\n  Inventory is empty. Nothing to search.\n";
        return;
    }

    cout << "\n ===== ITEM SEARCH =====\n";
    cout << "Inventory contains " << inventory.size() << " items\n\n";

    int choice;
    bool exitSearch = false;

    while (!exitSearch)
    {
        cout << "SEARCH OPTIONS:\n";
        cout << "1. Search by Name\n";
        cout << "2. Search by Quantity\n";
        cout << "3. Search by Price\n";
        cout << "4. Search by Total Value\n";
        cout << "5. Return to Main Menu\n";
        cout << "Enter choice (1-5): ";

        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << " Invalid input.\n";
            continue;
        }

        switch (choice)
        {
        case 1:
            searchByName(inventory);
            break;
        case 2:
            searchByQuantity(inventory);
            break;
        case 3:
            searchByPrice(inventory);
            break;
        case 4:
            searchByValue(inventory);
            break;
        case 5:
            exitSearch = true;
            cout << "\nReturning to main menu...\n";
            break;
        default:
            cout << " Invalid choice.\n";
        }

        if (!exitSearch)
        {
            cout << "\n"
                 << string(50, '=') << "\n";
        }
    }
}

// Search by name
void searchByName(const vector<InventoryItem> &inventory)
{
    cout << "\n--- Search by Item Name ---\n";

    string searchTerm;
    cout << "Enter item name (or part of name): ";
    cin.ignore();
    getline(cin, searchTerm);

    vector<InventoryItem> results;

    if (searchTerm.empty())
    {
        cout << "  No search term entered. Showing all items.\n";
        results = vector<InventoryItem>(inventory.begin(), inventory.end());
    }
    else
    {
        for (const auto &item : inventory)
        {
            if (containsIgnoreCase(item.getName(), searchTerm))
            {
                results.push_back(item);
            }
        }
    }

    // Display results
    if (results.empty())
    {
        cout << " No items found matching '" << searchTerm << "'.\n";
        return;
    }

    cout << "\n Found " << results.size() << " item(s):\n";
    cout << string(60, '-') << "\n";

    for (size_t i = 0; i < results.size(); i++)
    {
        cout << i + 1 << ". ";
        results[i].displayItem();
    }
}

// Search by quantity
void searchByQuantity(const vector<InventoryItem> &inventory)
{
    cout << "\n--- Search by Quantity ---\n";

    int option;
    cout << "1. Items with quantity less than\n";
    cout << "2. Items with quantity greater than\n";
    cout << "3. Items within quantity range\n";
    cout << "4. Items out of stock (quantity = 0)\n";
    cout << "Choose option (1-4): ";

    cin >> option;

    if (option < 1 || option > 4)
    {
        cout << " Invalid option.\n";
        return;
    }

    vector<InventoryItem> results;

    switch (option)
    {
    case 1:
    { // Less than
        int maxQty;
        cout << "Enter maximum quantity: ";
        cin >> maxQty;

        for (const auto &item : inventory)
        {
            if (item.getQuantity() < maxQty)
            {
                results.push_back(item);
            }
        }
        break;
    }
    case 2:
    { // Greater than
        int minQty;
        cout << "Enter minimum quantity: ";
        cin >> minQty;

        for (const auto &item : inventory)
        {
            if (item.getQuantity() > minQty)
            {
                results.push_back(item);
            }
        }
        break;
    }
    case 3:
    { // Range
        int minQty, maxQty;
        cout << "Enter minimum quantity: ";
        cin >> minQty;
        cout << "Enter maximum quantity: ";
        cin >> maxQty;

        if (minQty > maxQty)
        {
            swap(minQty, maxQty);
        }

        for (const auto &item : inventory)
        {
            int qty = item.getQuantity();
            if (qty >= minQty && qty <= maxQty)
            {
                results.push_back(item);
            }
        }
        break;
    }
    case 4:
    { // Out of stock
        for (const auto &item : inventory)
        {
            if (item.getQuantity() == 0)
            {
                results.push_back(item);
            }
        }
        break;
    }
    }

    // Display results
    if (results.empty())
    {
        cout << " No items found.\n";
        return;
    }

    cout << "\n Found " << results.size() << " item(s):\n";
    cout << string(60, '-') << "\n";

    for (size_t i = 0; i < results.size(); i++)
    {
        cout << i + 1 << ". ";
        results[i].displayItem();
    }
}

// Search by price
void searchByPrice(const vector<InventoryItem> &inventory)
{
    cout << "\n--- Search by Price ---\n";

    int option;
    cout << "1. Items cheaper than\n";
    cout << "2. Items more expensive than\n";
    cout << "3. Items within price range\n";
    cout << "Choose option (1-3): ";

    cin >> option;

    if (option < 1 || option > 3)
    {
        cout << " Invalid option.\n";
        return;
    }

    vector<InventoryItem> results;

    switch (option)
    {
    case 1:
    { // Cheaper than
        float maxPrice;
        cout << "Enter maximum price: $";
        cin >> maxPrice;

        for (const auto &item : inventory)
        {
            if (item.getPrice() < maxPrice)
            {
                results.push_back(item);
            }
        }
        break;
    }
    case 2:
    { // More expensive than
        float minPrice;
        cout << "Enter minimum price: $";
        cin >> minPrice;

        for (const auto &item : inventory)
        {
            if (item.getPrice() > minPrice)
            {
                results.push_back(item);
            }
        }
        break;
    }
    case 3:
    { // Price range
        float minPrice, maxPrice;
        cout << "Enter minimum price: $";
        cin >> minPrice;
        cout << "Enter maximum price: $";
        cin >> maxPrice;

        if (minPrice > maxPrice)
        {
            swap(minPrice, maxPrice);
        }

        for (const auto &item : inventory)
        {
            float price = item.getPrice();
            if (price >= minPrice && price <= maxPrice)
            {
                results.push_back(item);
            }
        }
        break;
    }
    }

    // Display results
    if (results.empty())
    {
        cout << " No items found.\n";
        return;
    }

    cout << "\n Found " << results.size() << " item(s):\n";
    cout << string(60, '-') << "\n";

    for (size_t i = 0; i < results.size(); i++)
    {
        cout << i + 1 << ". ";
        results[i].displayItem();
    }
}

// Search by value
void searchByValue(const vector<InventoryItem> &inventory)
{
    cout << "\n--- Search by Total Value ---\n";

    int option;
    cout << "1. Items with minimum value\n";
    cout << "2. Items with maximum value\n";
    cout << "3. Items within value range\n";
    cout << "Choose option (1-3): ";

    cin >> option;

    if (option < 1 || option > 3)
    {
        cout << " Invalid option.\n";
        return;
    }

    vector<InventoryItem> results;

    switch (option)
    {
    case 1:
    { // Minimum value
        float minValue;
        cout << "Enter minimum total value: $";
        cin >> minValue;

        for (const auto &item : inventory)
        {
            if (item.calculateItemValue() >= minValue)
            {
                results.push_back(item);
            }
        }
        break;
    }
    case 2:
    { // Maximum value
        float maxValue;
        cout << "Enter maximum total value: $";
        cin >> maxValue;

        for (const auto &item : inventory)
        {
            if (item.calculateItemValue() <= maxValue)
            {
                results.push_back(item);
            }
        }
        break;
    }
    case 3:
    { // Value range
        float minValue, maxValue;
        cout << "Enter minimum value: $";
        cin >> minValue;
        cout << "Enter maximum value: $";
        cin >> maxValue;

        if (minValue > maxValue)
        {
            swap(minValue, maxValue);
        }

        for (const auto &item : inventory)
        {
            float value = item.calculateItemValue();
            if (value >= minValue && value <= maxValue)
            {
                results.push_back(item);
            }
        }
        break;
    }
    }

    // Display results
    if (results.empty())
    {
        cout << " No items found.\n";
        return;
    }

    cout << "\n Found " << results.size() << " item(s):\n";
    cout << string(60, '-') << "\n";

    for (size_t i = 0; i < results.size(); i++)
    {
        cout << i + 1 << ". ";
        results[i].displayItem();
    }
}

// Calculate total inventory value
void calculateTotalValue(const vector<InventoryItem> &inventory)
{
    if (inventory.empty())
    {
        cout << "\n  Inventory is empty. No value to calculate.\n";
        return;
    }

    float totalValue = calculateTotalInventoryValue(inventory);
    int totalUnits = 0;
    int uniqueItems = inventory.size();

    for (const auto &item : inventory)
    {
        totalUnits += item.getQuantity();
    }

    cout << "\n ===== INVENTORY VALUE REPORT =====\n";
    cout << string(40, '=') << "\n";

    cout << left << setw(30) << "Unique Items:"
         << right << setw(10) << uniqueItems << "\n";

    cout << left << setw(30) << "Total Units in Stock:"
         << right << setw(10) << totalUnits << "\n";

    cout << left << setw(30) << "Total Inventory Value:"
         << "$" << right << setw(9) << fixed << setprecision(2) << totalValue << "\n";

    cout << left << setw(30) << "Average Item Value:"
         << "$" << right << setw(9) << fixed << setprecision(2)
         << (totalValue / uniqueItems) << "\n";

    cout << left << setw(30) << "Average Unit Value:"
         << "$" << right << setw(9) << fixed << setprecision(2)
         << (totalValue / totalUnits) << "\n";

    cout << string(40, '=') << "\n";
}

// Save inventory to file
void saveToFile(const vector<InventoryItem> &inventory, const string &filename)
{
    ofstream outFile(filename);

    if (!outFile)
    {
        cerr << "Error: Cannot open file '" << filename << "' for writing.\n";
        return;
    }

    // Simple format: one item per line
    for (const auto &item : inventory)
    {
        outFile << item.getName() << "\n"
                << item.getQuantity() << "\n"
                << fixed << item.getPrice() << "\n";
    }

    outFile.close();

    if (outFile.fail())
    {
        cerr << "Error: Failed to write to file.\n";
    }
    else
    {
        cout << " Saved " << inventory.size() << " items to '" << filename << "'\n";
    }
}

// Load inventory from file
void loadFromFile(vector<InventoryItem> &inventory, const string &filename)
{
    ifstream inFile(filename);

    if (!inFile)
    {
        cout << "No existing inventory file found. Starting with empty inventory.\n";
        return;
    }

    inventory.clear(); // Clear existing inventory

    string name;
    string quantityStr;
    string priceStr;
    int itemsLoaded = 0;

    while (getline(inFile, name) &&
           getline(inFile, quantityStr) &&
           getline(inFile, priceStr))
    {

        // Skip empty lines
        if (name.empty())
            continue;

        try
        {
            int quantity = stoi(quantityStr);
            float price = stof(priceStr);

            inventory.push_back(InventoryItem(name, quantity, price));
            itemsLoaded++;
        }
        catch (const exception &e)
        {
            cerr << "Warning: Skipping invalid item in file: "
                 << e.what() << "\n";
        }
    }

    inFile.close();

    if (inFile.fail() && !inFile.eof())
    {
        cerr << "Error: Problem reading file.\n";
    }

    if (itemsLoaded > 0)
    {
        cout << " Loaded " << itemsLoaded << " items from '" << filename << "'\n";
    }
    else
    {
        cout << "No items loaded from file.\n";
    }
}

// Convert string to lowercase
string toLower(const string &str)
{
    string result = str;
    transform(result.begin(), result.end(), result.begin(),
              [](unsigned char c)
              { return tolower(c); });
    return result;
}

// Case-insensitive substring search
bool containsIgnoreCase(const string &str, const string &substr)
{
    string strLower = toLower(str);
    string substrLower = toLower(substr);
    return strLower.find(substrLower) != string::npos;
}

// Helper function: Calculate total inventory value
float calculateTotalInventoryValue(const vector<InventoryItem> &inventory)
{
    float total = 0.0f;
    for (const auto &item : inventory)
    {
        total += item.calculateItemValue();
    }
    return total;
}