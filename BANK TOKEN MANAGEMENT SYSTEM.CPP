
#include <iostream>
#include <queue>
#include <stack>
using namespace std;

int main() {
    queue<string> normal;
    queue<string> priority;
    stack<string> history;

    int choice, token = 1;
    string name;

    do {
        cout << "\n1.Generate Token";
        cout << "\n2.Serve Customer";
        cout << "\n3.Show Pending Customers";
        cout << "\n4.Show Service History";
        cout << "\n0.Exit";
        cout << "\nEnter choice: ";
        cin >> choice;

        if (choice == 1) {
            int type;

            cout << "Enter Customer Name: ";
            cin >> name;

            cout << "1.Normal Customer";
            cout << "\n2.Senior Citizen";
            cout << "\n3.Differently-Abled";
            cout << "\nEnter Type: ";
            cin >> type;

            if (type == 1)
                normal.push(name);
            else if (type == 2 || type == 3)
                priority.push(name);
            else {
                cout << "Invalid type!";
                continue;
            }

            cout << "Token Number: " << token++;
        }

        else if (choice == 2) {
            if (!priority.empty()) {
                name = priority.front();
                priority.pop();
                cout << "Serving Priority Customer: " << name;
                history.push(name);
            }
            else if (!normal.empty()) {
                name = normal.front();
                normal.pop();
                cout << "Serving Normal Customer: " << name;
                history.push(name);
            }
            else {
                cout << "No customers waiting!";
            }
        }

        else if (choice == 3) {
            cout << "Normal Customers: " << normal.size();
            cout << "\nPriority Customers: " << priority.size();
        }

        else if (choice == 4) {
            cout << "Service History:\n";

            stack<string> temp = history;

            while (!temp.empty()) {
                cout << temp.top() << endl;
                temp.pop();
            }
        }

    } while (choice != 0);

    return 0;
}
