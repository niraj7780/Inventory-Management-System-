# Inventory Management System (C++)

This is a simple Inventory Management System written in C++ using **file handling** and **inheritance**.

---

## ✅ Features

- Add item to inventory  
- Display all items  
- Update item details  
- Remove item from inventory  
- Low stock alert  
- Stores data in a file (`inventory.txt`)  
- Uses inheritance for file operations  

---

## 🧠 How It Works

### 📌 Class Structure

#### 1. `FileHandler` (Base Class)
Handles file operations:

- `writeToFile()` : writes data to file  
- `readFromFile()` : reads data from file  

#### 2. `Inventory` (Derived Class)
Uses `FileHandler` methods and adds inventory operations:

- `addItem()`  
- `displayItems()`  
- `updateItem()`  
- `removeItem()`  
- `lowStockAlert()`  

---

## 📁 File Format

Each line in `inventory.txt` stores:

