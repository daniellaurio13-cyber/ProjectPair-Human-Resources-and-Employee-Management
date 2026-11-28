

#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

const int MAX = 50;      // max number of employees
const int QUARTERS = 4;  // Q1 - Q4

// ----- 1D arrays: employee records -----
int    id[MAX];
string name[MAX];
string department[MAX];
double salary[MAX];

// ----- 2D array: attendance[employee][quarter] (days present) -----
int attendance[MAX][QUARTERS];

int empCount = 0; // number of employees currently stored

// Find an employee's array index by ID. Returns -1 if not found.
int findEmployee(int searchID) {
    for (int i = 0; i < empCount; i++) {
        if (id[i] == searchID) {
            return i;
        }
    }
    return -1;
}

void addRecord() {
    if (empCount >= MAX) {
        cout << "Employee list is full.\n";
        return;
    }

    cout << "\n--- Add Employee ---\n";
    cout << "Employee ID: ";
    cin >> id[empCount];

    if (findEmployee(id[empCount]) != -1 && findEmployee(id[empCount]) != empCount) {
        cout << "That ID already exists.\n";
        return;
    }

    cin.ignore();
    cout << "Name: ";
    getline(cin, name[empCount]);
    cout << "Department: ";
    getline(cin, department[empCount]);
    cout << "Monthly Salary: ";
    cin >> salary[empCount];

    for (int q = 0; q < QUARTERS; q++) {
        cout << "Days present in Q" << (q + 1) << " (0-90): ";
        cin >> attendance[empCount][q];
    }

    empCount++;
    cout << "Employee added.\n";
}

void viewRecords() {
    if (empCount == 0) {
        cout << "No employees yet.\n";
        return;
    }

    cout << "\n--- Employee Records ---\n";
    for (int i = 0; i < empCount; i++) {
        cout << "ID: " << id[i] << " | Name: " << name[i]
             << " | Dept: " << department[i]
             << " | Salary: " << fixed << setprecision(2) << salary[i] << endl;

        cout << "   Attendance: ";
        for (int q = 0; q < QUARTERS; q++) {
            cout << "Q" << (q + 1) << "=" << attendance[i][q] << "  ";
        }
        cout << endl;
    }
}

void searchRecord() {
    cout << "\nEnter Employee ID to search: ";
    int searchID;
    cin >> searchID;

    int i = findEmployee(searchID);
    if (i == -1) {
        cout << "Employee not found.\n";
    } else {
        cout << "Found -> Name: " << name[i] << " | Dept: " << department[i]
             << " | Salary: " << fixed << setprecision(2) << salary[i] << endl;
    }
}

void updateRecord() {
    cout << "\nEnter Employee ID to update: ";
    int searchID;
    cin >> searchID;

    int i = findEmployee(searchID);
    if (i == -1) {
        cout << "Employee not found.\n";
        return;
    }

    cout << "New Department: ";
    cin.ignore();
    getline(cin, department[i]);
    cout << "New Salary: ";
    cin >> salary[i];

    cout << "Record updated.\n";
}

void deleteRecord() {
    cout << "\nEnter Employee ID to delete: ";
    int searchID;
    cin >> searchID;

    int i = findEmployee(searchID);
    if (i == -1) {
        cout << "Employee not found.\n";
        return;
    }

    // shift everything after index i one step left
    for (int j = i; j < empCount - 1; j++) {
        id[j] = id[j + 1];
        name[j] = name[j + 1];
        department[j] = department[j + 1];
        salary[j] = salary[j + 1];
        for (int q = 0; q < QUARTERS; q++) {
            attendance[j][q] = attendance[j + 1][q];
        }
    }
    empCount--;
    cout << "Record deleted.\n";
}

void displaySummary() {
    if (empCount == 0) {
        cout << "No employees yet.\n";
        return;
    }

    double totalPayroll = 0;
    int bestIndex = 0;
    int bestTotal = -1;

    for (int i = 0; i < empCount; i++) {
        totalPayroll += salary[i];

        int yearTotal = 0;
        for (int q = 0; q < QUARTERS; q++) {
            yearTotal += attendance[i][q];
        }
        if (yearTotal > bestTotal) {
            bestTotal = yearTotal;
            bestIndex = i;
        }
    }

    cout << "\n--- HR Summary ---\n";
    cout << "Total Employees: " << empCount << endl;
    cout << fixed << setprecision(2);
    cout << "Total Payroll: " << totalPayroll << endl;
    cout << "Average Salary: " << (totalPayroll / empCount) << endl;
    cout << "Best Attendance: " << name[bestIndex] << " (" << bestTotal << " days)\n";
}

int main() {
    int choice;

    do {
        cout << "\n====================================\n";
        cout << "   HR EMPLOYEE MANAGEMENT SYSTEM\n";
        cout << "====================================\n";
        cout << "1. Add Record\n";
        cout << "2. View Records\n";
        cout << "3. Search Record\n";
        cout << "4. Update Record\n";
        cout << "5. Delete Record\n";
        cout << "6. Display Summary\n";
        cout << "7. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) addRecord();
        else if (choice == 2) viewRecords();
        else if (choice == 3) searchRecord();
        else if (choice == 4) updateRecord();
        else if (choice == 5) deleteRecord();
        else if (choice == 6) displaySummary();
        else if (choice == 7) cout << "Exiting program...\n";
        else cout << "Invalid choice.\n";

    } while (choice != 7);

    return 0;
}
