#include "InventoryItem.h"
#include <iostream>
#include <iomanip>

// Default constructor
InventoryItem::InventoryItem() : name("Unnamed Item"), quantity(0), price(0.0f) {}

// Constructor with parameters
InventoryItem::InventoryItem(std::string itemName, int itemQuantity, float itemPrice)
    : name(itemName), quantity(itemQuantity), price(itemPrice) {}

// Getters
std::string InventoryItem::getName() const
{
    return name;
}

int InventoryItem::getQuantity() const
{
    return quantity;
}

float InventoryItem::getPrice() const
{
    return price;
}

// Setters
void InventoryItem::setName(std::string newName)
{
    name = newName;
}

void InventoryItem::setQuantity(int newQuantity)
{
    if (newQuantity >= 0)
    {
        quantity = newQuantity;
    }
}

void InventoryItem::setPrice(float newPrice)
{
    if (newPrice >= 0)
    {
        price = newPrice;
    }
}

// Display item details
void InventoryItem::displayItem() const
{
    std::cout << std::left << std::setw(25) << name
              << std::setw(10) << quantity
              << "$" << std::right << std::setw(10) << std::fixed << std::setprecision(2) << price
              << "   Total: $" << std::setw(10) << calculateItemValue() << std::endl;
}

// Calculate total value for this item
float InventoryItem::calculateItemValue() const
{
    return quantity * price;
}

// Comparison operator for sorting by name
bool InventoryItem::operator<(const InventoryItem &other) const
{
    return name < other.name;
}