// Smart Hospital Patient Record Management System
#include <iostream>
#include <list>
#include <unordered_map>
using namespace std;

struct Patient {
    int id;
    string name;
    int age;
};

int main() {
    list<Patient> patients;                 // Linked List
    unordered_map<int, Patient> patientHash; // Hash Table

    patients.push_back({101, "Amit", 25});
    patients.push_back({102, "Neha", 30});
    patients.push_back({103, "Rahul", 40});

    for (const auto &p : patients) patientHash[p.id] = p;

    cout << "All Patient Records:\n";
    for (const auto &p : patients)
        cout << p.id << " " << p.name << " " << p.age << endl;

    int searchId = 102;
    cout << "\nSearching Patient ID " << searchId << ":\n";
    if (patientHash.count(searchId))
        cout << "Found: " << patientHash[searchId].name
             << ", Age: " << patientHash[searchId].age << endl;
    else cout << "Patient not found\n";

    // Delete a patient from both structures
    patients.remove_if([](const Patient &p) { return p.id == 101; });
    patientHash.erase(101);

    cout << "\nAfter deleting Patient ID 101:\n";
    for (const auto &p : patients)
        cout << p.id << " " << p.name << " " << p.age << endl;
    return 0;
}
