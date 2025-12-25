#include <iostream>
#include <vector>
#include <fstream>
#include <algorithm>

using namespace std;

class Product {
public:
    int id;
    string name;
    int quantity;
    double price;

    Product() {}

    Product(int id, string name, int quantity, double price) {
        this->id = id;
        this->name = name;
        this->quantity = quantity;
        this->price = price;
    }
};

class Inventory {
private:
    vector<Product> products;
    const string filename = "inventory.txt";

public:
    Inventory() {
        loadFromFile();
    }

    // Add product
    void addProduct() {
        int id, quantity;
        string name;
        double price;

        cout << "Enter Product ID: ";
        cin >> id;
        cin.ignore();
        cout << "Enter Product Name: ";
        getline(cin, name);
        cout << "Enter Quantity: ";
        cin >> quantity;
        cout << "Enter Price: ";
        cin >> price;

        products.emplace_back(id, name, quantity, price);
        saveToFile();
        cout << "Product added successfully!\n";
    }

    // Display all products
    void displayProducts() {
        if (products.empty()) {
            cout << "Inventory is empty.\n";
            return;
        }

        cout << "\nID\tName\t\tQty\tPrice\n";
        cout << "------------------------------------\n";
        for (const auto &p : products) {
            cout << p.id << "\t" << p.name << "\t\t"
                 << p.quantity << "\t" << p.price << endl;
        }
    }

    // Search product by ID
    void searchProduct() {
        int id;
        cout << "Enter Product ID to search: ";
        cin >> id;

        auto it = find_if(products.begin(), products.end(),
                          [id](const Product &p) { return p.id == id; });

        if (it != products.end()) {
            cout << "Product Found:\n";
            cout << "Name: " << it->name
                 << "\nQuantity: " << it->quantity
                 << "\nPrice: " << it->price << endl;
        } else {
            cout << "Product not found.\n";
        }
    }

    // Update stock
    void updateStock() {
        int id, qty;
        cout << "Enter Product ID: ";
        cin >> id;
        cout << "Enter New Quantity: ";
        cin >> qty;

        for (auto &p : products) {
            if (p.id == id) {
                p.quantity = qty;
                saveToFile();
                cout << "Stock updated successfully!\n";
                return;
            }
        }
        cout << "Product not found.\n";
    }

    // Low stock tracking
    void lowStockAlert() {
        int threshold = 5;
        cout << "\nLow Stock Products (Qty < " << threshold << "):\n";
        bool found = false;

        for (const auto &p : products) {
            if (p.quantity < threshold) {
                cout << p.name << " (Qty: " << p.quantity << ")\n";
                found = true;
            }
        }

        if (!found)
            cout << "No low-stock products.\n";
    }

    // Save data to file
    void saveToFile() {
        ofstream out(filename);
        for (const auto &p : products) {
            out << p.id << "," << p.name << ","
                << p.quantity << "," << p.price << endl;
        }
        out.close();
    }

    // Load data from file
    void loadFromFile() {
        ifstream in(filename);
        if (!in)
            return;

        products.clear();
        Product p;
        char comma;

        while (in >> p.id >> comma) {
            getline(in, p.name, ',');
            in >> p.quantity >> comma >> p.price;
            products.push_back(p);
        }
        in.close();
    }
};

int main() {
    Inventory inventory;
    int choice;

    do {
        cout << "\n--- Inventory Management System ---\n";
        cout << "1. Add Product\n";
        cout << "2. Display Inventory\n";
        cout << "3. Search Product\n";
        cout << "4. Update Stock\n";
        cout << "5. Low Stock Alert\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            inventory.addProduct();
            break;
        case 2:
            inventory.displayProducts();
            break;
        case 3:
            inventory.searchProduct();
            break;
        case 4:
            inventory.updateStock();
            break;
        case 5:
            inventory.lowStockAlert();
            break;
        case 6:
            cout << "Exiting...\n";
            break;
        default:
            cout << "Invalid choice.\n";
        }
    } while (choice != 6);

    return 0;
}