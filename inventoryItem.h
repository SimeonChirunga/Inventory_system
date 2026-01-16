#ifndef INVENTORYITEM_H
#define INVENTORYITEM_H

#include <string>

class InventoryItem
{
private:
    std::string name;
    int quantity;
    float price;

public:
    // Constructors
    InventoryItem();
    InventoryItem(std::string itemName, int itemQuantity, float itemPrice);

    // Getters
    std::string getName() const;
    int getQuantity() const;
    float getPrice() const;

    // Setters
    void setName(std::string newName);
    void setQuantity(int newQuantity);
    void setPrice(float newPrice);

    // Display function
    void displayItem() const;

    // Calculate total value for this item
    float calculateItemValue() const;

    // Comparison operators for sorting
    bool operator<(const InventoryItem &other) const;
};

#endif