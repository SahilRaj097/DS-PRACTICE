
#include <iostream>
#include <queue>
#include <stack>
using namespace std;

int main() {
    queue<string> orders;
    stack<string> cancelled;
    int choice;
    string name;

    do {
        cout << "\n1.Add Order";
        cout << "\n2.Process Order";
        cout << "\n3.Cancel Order";
        cout << "\n4.Show Cancelled Orders";
        cout << "\n0.Exit";
        cout << "\nEnter choice: ";
        cin >> choice;

        if (choice == 1) {
            cout << "Enter Customer Name: ";
            cin >> name;
            orders.push(name);
            cout << "Order added!";
        }

        else if (choice == 2) {
            if (orders.empty()) {
                cout << "No orders available";
            }
            else {
                name = orders.front();
                orders.pop();
                cout << "Processing Order: " << name;
            }
        }

        else if (choice == 3) {
            cout << "Enter Customer Name: ";
            cin >> name;
            cancelled.push(name);
            cout << "Order cancellation recorded!";
        }

        else if (choice == 4) {
            cout << "Cancelled Orders:\n";

            stack<string> temp = cancelled;

            while (!temp.empty()) {
                cout << temp.top() << endl;
                temp.pop();
            }
        }

    } while (choice != 0);

    return 0;
}
