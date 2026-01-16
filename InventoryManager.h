#ifndef INVENTORYMANAGER_H
#define INVENTORYMANAGER_H

#include <vector>
#include <string>
#include "InventoryItem.h"

// Menu and display functions
void displayMenu();
void displayInventory(const std::vector<InventoryItem> &inventory);

// CRUD operations
void addItem(std::vector<InventoryItem> &inventory);
void removeItem(std::vector<InventoryItem> &inventory);
void searchItem(const std::vector<InventoryItem> &inventory);
void calculateTotalValue(const std::vector<InventoryItem> &inventory);

// File operations
void saveToFile(const std::vector<InventoryItem> &inventory, const std::string &filename);
void loadFromFile(std::vector<InventoryItem> &inventory, const std::string &filename);

// Helper functions for removeItem
void removeByIndex(std::vector<InventoryItem> &inventory);
void removeByName(std::vector<InventoryItem> &inventory);
void removeAllItems(std::vector<InventoryItem> &inventory);

// Helper functions for searchItem
void searchByName(const std::vector<InventoryItem> &inventory);
void searchByQuantity(const std::vector<InventoryItem> &inventory);
void searchByPrice(const std::vector<InventoryItem> &inventory);
void searchByValue(const std::vector<InventoryItem> &inventory);

// Utility functions
std::string toLower(const std::string &str);
bool containsIgnoreCase(const std::string &str, const std::string &substr);
float calculateTotalInventoryValue(const std::vector<InventoryItem> &inventory);

#endif