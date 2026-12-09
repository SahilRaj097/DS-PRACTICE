
#include <iostream>
#include <queue>
#include <stack>
using namespace std;

int main() {
    queue<string> calls;
    stack<string> history;
    int choice;
    string name;

    do {
        cout << "\n1.Add Call";
        cout << "\n2.Process Call";
        cout << "\n3.Show Call History";
        cout << "\n4.IVR Menu";
        cout << "\n0.Exit";
        cout << "\nEnter choice: ";
        cin >> choice;

        if (choice == 1) {
            cout << "Enter Customer Name: ";
            cin >> name;
            calls.push(name);
            cout << "Call added!";
        }

        else if (choice == 2) {
            if (calls.empty()) {
                cout << "No calls available";
            }
            else {
                name = calls.front();
                calls.pop();
                history.push(name);
                cout << "Processing call: " << name;
            }
        }

        else if (choice == 3) {
            cout << "Call History:\n";
            stack<string> temp = history;

            while (!temp.empty()) {
                cout << temp.top() << endl;
                temp.pop();
            }
        }

        else if (choice == 4) {
            cout << "\n1.Technical Support";
            cout << "\n2.Billing Support";
            cout << "\n3.General Support";
            cout << "\nSelect option: ";
            cin >> choice;
            cout << "Option selected!";
        }

    } while (choice != 0);

    return 0;
}
