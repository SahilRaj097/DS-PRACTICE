
#include <iostream>
using namespace std;

struct Product {
    int id, price, quantity;
};

int main() {
    Product p[50], temp;
    int n, choice, key;

    cout << "Enter number of products: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        cout << "Enter ID, Price and Quantity: ";
        cin >> p[i].id >> p[i].price >> p[i].quantity;
    }

    do {
        cout << "\n1.Display Products";
        cout << "\n2.Search Product";
        cout << "\n3.Sort by Price";
        cout << "\n0.Exit";
        cout << "\nEnter choice: ";
        cin >> choice;

        if (choice == 1) {
            for (int i = 0; i < n; i++)
                cout << p[i].id << " "
                     << p[i].price << " "
                     << p[i].quantity << endl;
        }

        else if (choice == 2) {
            cout << "Enter Product ID: ";
            cin >> key;

            bool found = false;

            for (int i = 0; i < n; i++) {
                if (p[i].id == key) {
                    cout << "Price: " << p[i].price;
                    cout << "\nQuantity: " << p[i].quantity;
                    found = true;
                    break;
                }
            }

            if (!found)
                cout << "Product not found";
        }

        else if (choice == 3) {
            for (int i = 0; i < n - 1; i++) {
                for (int j = 0; j < n - i - 1; j++) {
                    if (p[j].price > p[j + 1].price) {
                        temp = p[j];
                        p[j] = p[j + 1];
                        p[j + 1] = temp;
                    }
                }
            }

            cout << "Products sorted by price!\n";

            for (int i = 0; i < n; i++)
                cout << p[i].id << " "
                     << p[i].price << " "
                     << p[i].quantity << endl;
        }

    } while (choice != 0);

    return 0;
}
