#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

class Employee {                       // base class
protected:
    int id; string name;
public:
    Employee(int i, string n) : id(i), name(n) {}
    virtual ~Employee() {}
    virtual double salary() const = 0; // pure virtual
    void print() const {
        cout << id << " " << name << ": Rs. " << salary() << endl;
    }
};

class Salaried : public Employee {     // monthly wage
    double monthly;
    int days, leaves;
public:
    Salaried(int i, string n, double m, int d, int l)
        : Employee(i, n), monthly(m), days(d), leaves(l) {}
    double salary() const override {
        return monthly * (days - leaves) / days;   // pay for days worked
    }
};

class Hourly : public Employee {       // hourly wage
    double daySalary, inTime, outTime;
public:
    Hourly(int i, string n, double s, double a, double b)
        : Employee(i, n), daySalary(s), inTime(a), outTime(b) {}
    double salary() const override {
        double hours = min(outTime, 17.0) - max(inTime, 9.0);
        if (hours < 0) hours = 0;
        return daySalary * hours / 8;              // full day = 8 hours
    }
};

int main() {
    int n;
    cout << "Number of employees: ";
    cin >> n;

    vector<Employee*> staff;
    for (int k = 1; k <= n; k++) {
        char type;
        int id;
        string name;
        cout << "\nEmployee " << k << "\n";
        cout << "  Type (S = salaried, H = hourly): ";
        cin >> type;
        cout << "  ID: ";
        cin >> id;
        cout << "  Name: ";
        cin >> name;
        if (type == 'S' || type == 's') {
            double monthly;
            int days, leaves;
            cout << "  Monthly salary: ";
            cin >> monthly;
            cout << "  Days in this month: ";
            cin >> days;
            cout << "  Unpaid leave days: ";
            cin >> leaves;
            staff.push_back(new Salaried(id, name, monthly, days, leaves));
        } else {
            double daySalary, inTime, outTime;
            cout << "  Full day salary (9 to 17): ";
            cin >> daySalary;
            cout << "  In time (24-hour): ";
            cin >> inTime;
            cout << "  Out time (24-hour): ";
            cin >> outTime;
            staff.push_back(new Hourly(id, name, daySalary, inTime, outTime));
        }
    }

    cout << fixed;                     // show amounts with 2 decimals
    cout.precision(2);
    cout << "\n--- Pay Report ---\n";
    for (Employee* e : staff)          // polymorphic call
        e->print();

    for (Employee* e : staff) delete e;
    return 0;
}
