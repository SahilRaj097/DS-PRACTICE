// University Student Registration and Course Enrollment System
#include <iostream>
#include <list>
#include <unordered_map>
using namespace std;

struct Student {
    int roll;
    string name;
    string course;
};

int main() {
    list<Student> students;                 // Linked List
    unordered_map<int, Student> studentHash; // Hash Table

    students.push_back({1, "Aman", "CSE"});
    students.push_back({2, "Priya", "AI"});
    students.push_back({3, "Rohit", "IT"});

    for (const auto &s : students) studentHash[s.roll] = s;

    cout << "Registered Students:\n";
    for (const auto &s : students)
        cout << s.roll << " " << s.name << " " << s.course << endl;

    int roll = 2;
    cout << "\nSearching Roll Number " << roll << ": ";
    if (studentHash.count(roll))
        cout << studentHash[roll].name << " - " << studentHash[roll].course << endl;
    else cout << "Student not found\n";

    // Update course
    if (studentHash.count(1)) studentHash[1].course = "CSE-AI";
    for (auto &s : students)
        if (s.roll == 1) s.course = "CSE-AI";

    // Withdraw student
    students.remove_if([](const Student &s) { return s.roll == 3; });
    studentHash.erase(3);

    cout << "\nAfter update and withdrawal:\n";
    for (const auto &s : students)
        cout << s.roll << " " << s.name << " " << s.course << endl;
    return 0;
}
