#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>   // ✅ Add this

using namespace std;

// Base class for file handling
class FileHandler {
public:
    void writeToFile(const string& filename, const vector<string>& data) {
        ofstream outFile(filename);

        if (outFile.is_open()) {
            for (auto &line : data) {
                outFile << line << "\n";
            }
            outFile.close();
        } else {
            cout << "Error opening file for writing: " << filename << endl;
        }
    }

    vector<string> readFromFile(const string& filename) {
        vector<string> data;
        ifstream inFile(filename);

        if (inFile.is_open()) {
            string line;
            while (getline(inFile, line)) {
                data.push_back(line);
            }
            inFile.close();
        } else {
            cout << "Error opening file for reading: " << filename << endl;
        }
        return data;
    }
};

// Derived class for inventory
class Inventory : public FileHandler {
private:
    string filename;

public:
    Inventory(string fname) {
        filename = fname;
    }

    void addItem() {
        string name;
        int qty;
        float price;

        cout << "Enter item name: ";
        cin >> name;
        cout << "Enter quantity: ";
        cin >> qty;
        cout << "Enter price: ";
        cin >> price;

        vector<string> data = readFromFile(filename);
        data.push_back(name + " " + to_string(qty) + " " + to_string(price));
        writeToFile(filename, data);

        cout << "Item added successfully!" << endl;
    }

    void displayItems() {
        vector<string> data = readFromFile(filename);

        cout << "----- Inventory Items -----" << endl;
        for (auto &line : data) {
            cout << line << endl;
        }
    }

    void updateItem() {
        string name;
        cout << "Enter item name to update: ";
        cin >> name;

        vector<string> data = readFromFile(filename);
        bool found = false;

        for (int i = 0; i < data.size(); i++) {
            if (data[i].find(name) == 0) {
                int qty;
                float price;
                cout << "Enter new quantity: ";
                cin >> qty;
                cout << "Enter new price: ";
                cin >> price;

                data[i] = name + " " + to_string(qty) + " " + to_string(price);
                found = true;
                break;
            }
        }

        if (found) {
            writeToFile(filename, data);
            cout << "Item updated successfully!" << endl;
        } else {
            cout << "Item not found!" << endl;
        }
    }

    void removeItem() {
        string name;
        cout << "Enter item name to remove: ";
        cin >> name;

        vector<string> data = readFromFile(filename);
        bool found = false;

        for (int i = 0; i < data.size(); i++) {
            if (data[i].find(name) == 0) {
                data.erase(data.begin() + i);
                found = true;
                break;
            }
        }

        if (found) {
            writeToFile(filename, data);
            cout << "Item removed successfully!" << endl;
        } else {
            cout << "Item not found!" << endl;
        }
    }

    void lowStockAlert(int limit) {
        vector<string> data = readFromFile(filename);

        cout << "----- Low Stock Items -----" << endl;
        for (auto &line : data) {
            string name;
            int qty;
            float price;

            stringstream ss(line);   // ✅ now works
            ss >> name >> qty >> price;

            if (qty < limit) {
                cout << name << " (Qty: " << qty << ")" << endl;
            }
        }
    }
};

int main() {
    Inventory inv("inventory.txt");
    int choice;

    do {
        cout << "\nInventory Management System\n";
        cout << "1. Add Item\n";
        cout << "2. Display Items\n";
        cout << "3. Update Item\n";
        cout << "4. Remove Item\n";
        cout << "5. Low Stock Alert\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                inv.addItem();
                break;
            case 2:
                inv.displayItems();
                break;
            case 3:
                inv.updateItem();
                break;
            case 4:
                inv.removeItem();
                break;
            case 5: {
                int limit;
                cout << "Enter stock limit: ";
                cin >> limit;
                inv.lowStockAlert(limit);
                break;
            }
            case 0:
                cout << "Exiting program." << endl;
                break;
            default:
                cout << "Invalid choice!" << endl;
        }
    } while (choice != 0);

    return 0;
}
