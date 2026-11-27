// Concepts: Inheritance, Virtual functions, File handling
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
using namespace std;
 
// ---------- Base class (abstract) ----------
class Employee {
protected:
    int id;
    string name;
public:
    Employee(int id, const string &name) : id(id), name(name) {}
    virtual ~Employee() {}
 
    virtual double salary() const = 0;
    virtual string type() const = 0;
    virtual void save(ofstream &out) const = 0;
 
    void display() const {
        cout << id << " " << name << " " << type()
             << " Salary = " << salary() << endl;
    }
};
 
// ---------- Derived class 1 ----------
class FullTime : public Employee {
protected:
    double basic;
public:
    FullTime(int id, const string &name, double basic)
        : Employee(id, name), basic(basic) {}
    double salary() const override { return basic * 1.3; }
    string type() const override { return "FullTime"; }
    void save(ofstream &out) const override {
        out << "FT " << id << " " << name << " " << basic << "\\n";
    }
};
 
// ---------- Derived class 2 (child of FullTime) ----------
class Manager : public FullTime {
    double bonus;
public:
    Manager(int id, const string &name, double basic, double bonus)
        : FullTime(id, name, basic), bonus(bonus) {}
    double salary() const override { return FullTime::salary() + bonus; }
    string type() const override { return "Manager"; }
    void save(ofstream &out) const override {
        out << "MG " << id << " " << name << " " << basic << " " << bonus << "\\n";
    }
};
 
// ---------- Derived class 3 ----------
class PartTime : public Employee {
    double hours, rate;
public:
    PartTime(int id, const string &name, double hours, double rate)
        : Employee(id, name), hours(hours), rate(rate) {}
    double salary() const override { return hours * rate; }
    string type() const override { return "PartTime"; }
    void save(ofstream &out) const override {
        out << "PT " << id << " " << name << " " << hours << " " << rate << "\\n";
    }
};
 
// ---------- File handling ----------
void saveAll(const vector<Employee*> &staff) {
    ofstream out("employees.txt");
    if (!out) { cerr << "cannot open file for write\\n"; return; }
    for (Employee *e : staff) e->save(out);
    cout << "Saved " << staff.size() << " employee(s)\\n";
}
 
void loadAll(vector<Employee*> &staff) {
    ifstream in("employees.txt");
    if (!in) { cerr << "cannot open file for read\\n"; return; }
    for (Employee *e : staff) delete e;
    staff.clear();
 
    string tag, name;
    int id;
    double a, b;
    while (in >> tag >> id >> name) {
        if (tag == "FT")      { in >> a;      staff.push_back(new FullTime(id, name, a)); }
        else if (tag == "MG") { in >> a >> b; staff.push_back(new Manager(id, name, a, b)); }
        else if (tag == "PT") { in >> a >> b; staff.push_back(new PartTime(id, name, a, b)); }
    }
    cout << "Loaded " << staff.size() << " employee(s)\\n";
}
 
int main() {
    vector<Employee*> staff;
    int choice;
    do {
        cout << "\\n1.Add 2.Show all   3.Save   4.Load   0.Exit : ";
        cin >> choice;
 
        if (choice == 1) {
            int type, id;
            string name;
            double a, b;
            cout << "Type (1=FullTime 2=Manager 3=PartTime): ";
            cin >> type;
            cout << "Id and name: ";
            cin >> id >> name;
            if (type == 1) {
                cout << "Basic pay: "; cin >> a;
                staff.push_back(new FullTime(id, name, a));
            } else if (type == 2) {
                cout << "Basic pay and bonus: "; cin >> a >> b;
                staff.push_back(new Manager(id, name, a, b));
            } else if (type == 3) {
                cout << "Hours and rate per hour: "; cin >> a >> b;
                staff.push_back(new PartTime(id, name, a, b));
            } else cout << "Invalid type\\n";
        }
        else if (choice == 2) {
            for (Employee *e : staff) e->display();
        }
        else if (choice == 3) saveAll(staff);
        else if (choice == 4) loadAll(staff);
    } while (choice != 0);
 
    for (Employee *e : staff) delete e;
    return 0;
}