// E-Commerce Product Catalog and Inventory System
#include <iostream>
#include <list>
#include <unordered_map>
using namespace std;

struct Product {
    int id;
    string name;
    double price;
};

int main() {
    list<Product> products;                  // Linked List
    unordered_map<int, Product> productHash; // Hash Table

    products.push_back({201, "Keyboard", 750});
    products.push_back({202, "Mouse", 400});
    products.push_back({203, "Monitor", 8500});

    for (const auto &p : products) productHash[p.id] = p;

    cout << "Available Products:\n";
    for (const auto &p : products)
        cout << p.id << " " << p.name << " Rs." << p.price << endl;

    int id = 202;
    cout << "\nSearch Product ID " << id << ": ";
    if (productHash.count(id))
        cout << productHash[id].name << " Rs." << productHash[id].price << endl;
    else cout << "Product not found\n";

    // Update product price
    if (productHash.count(201)) productHash[201].price = 800;
    for (auto &p : products)
        if (p.id == 201) p.price = 800;

    // Remove discontinued product
    products.remove_if([](const Product &p) { return p.id == 203; });
    productHash.erase(203);

    cout << "\nUpdated Product Catalog:\n";
    for (const auto &p : products)
        cout << p.id << " " << p.name << " Rs." << p.price << endl;
    return 0;
}
