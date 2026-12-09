
#include <iostream>
using namespace std;

struct Student {
    int roll, marks;
};

int main() {
    Student s[50], temp;
    int n, choice, key;

    cout << "Enter number of students: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        cout << "Enter Roll Number and Marks: ";
        cin >> s[i].roll >> s[i].marks;
    }

    do {
        cout << "\n1.Display Students";
        cout << "\n2.Search Student";
        cout << "\n3.Sort by Marks";
        cout << "\n0.Exit";
        cout << "\nEnter choice: ";
        cin >> choice;

        if (choice == 1) {
            for (int i = 0; i < n; i++)
                cout << s[i].roll << " " << s[i].marks << endl;
        }

        else if (choice == 2) {
            cout << "Enter Roll Number: ";
            cin >> key;

            bool found = false;

            for (int i = 0; i < n; i++) {
                if (s[i].roll == key) {
                    cout << "Marks: " << s[i].marks;
                    found = true;
                    break;
                }
            }

            if (!found)
                cout << "Student not found";
        }

        else if (choice == 3) {
            for (int i = 0; i < n - 1; i++) {
                for (int j = 0; j < n - i - 1; j++) {
                    if (s[j].marks < s[j + 1].marks) {
                        temp = s[j];
                        s[j] = s[j + 1];
                        s[j + 1] = temp;
                    }
                }
            }

            cout << "Merit List:\n";
            for (int i = 0; i < n; i++)
                cout << s[i].roll << " " << s[i].marks << endl;
        }

    } while (choice != 0);

    return 0;
}
