// Smart Warehouse Inventory System
#include <iostream>
#include <queue>
using namespace std;

struct Product {
    int id, quantity;
    string name;
    Product *left, *right;
    Product(int i, string n, int q) : id(i), quantity(q), name(n), left(NULL), right(NULL) {}
};
Product* insert(Product* r, int id, string name, int q) {
    if (!r) return new Product(id, name, q);
    if (id < r->id) r->left = insert(r->left, id, name, q);
    else if (id > r->id) r->right = insert(r->right, id, name, q);
    return r;
}
void inorder(Product* r) {
    if (!r) return;
    inorder(r->left); cout << r->id << " " << r->name << " Qty:" << r->quantity << endl; inorder(r->right);
}
void preorder(Product* r) {
    if (!r) return;
    cout << r->id << " " << r->name << endl; preorder(r->left); preorder(r->right);
}
void postorder(Product* r) {
    if (!r) return;
    postorder(r->left); postorder(r->right); cout << r->id << " " << r->name << endl;
}
int main() {
    Product* root = NULL;
    root = insert(root, 300, "Laptop", 12);
    root = insert(root, 200, "Mouse", 50);
    root = insert(root, 400, "Keyboard", 25);
    root = insert(root, 100, "Monitor", 8);

    cout << "Inventory Inorder (sorted by Product ID):\n"; inorder(root);
    cout << "\nPreorder:\n"; preorder(root);
    cout << "\nPostorder:\n"; postorder(root);

    priority_queue<pair<int,string>, vector<pair<int,string>>, greater<pair<int,string>>> restock;
    restock.push({8, "Monitor"});
    restock.push({12, "Laptop"});
    restock.push({50, "Mouse"});
    restock.push({25, "Keyboard"});

    cout << "\nRestock requests (lowest stock first):\n";
    while (!restock.empty()) {
        cout << restock.top().second << " - quantity " << restock.top().first << endl;
        restock.pop();
    }
    return 0;
}
