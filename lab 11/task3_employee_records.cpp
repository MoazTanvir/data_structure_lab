#include <iostream>
#include <string>
using namespace std;

const int TABLE_SIZE = 10;

class Employee {
public:
    int id;
    string name;
    int salary;
    Employee* next;

    Employee(int id, string name, int salary) {
        this->id = id;
        this->name = name;
        this->salary = salary;
        next = NULL;
    }

    string info() {
        return "[" + to_string(id) + ", " + name + ", " + to_string(salary) + "]";
    }
};

class EmployeeHashTable {
private:
    Employee* table[TABLE_SIZE];

    int hashFunction(int id) {
        return id % TABLE_SIZE;
    }

    Employee* findEmployee(int id) {
        Employee* current = table[hashFunction(id)];
        while (current != NULL) {
            if (current->id == id)
                return current;
            current = current->next;
        }
        return NULL;
    }

public:
    EmployeeHashTable() {
        for (int i = 0; i < TABLE_SIZE; i++)
            table[i] = NULL;
    }

    ~EmployeeHashTable() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            Employee* current = table[i];
            while (current != NULL) {
                Employee* temp = current;
                current = current->next;
                delete temp;
            }
        }
    }

    void insertEmployee(int id, string name, int salary) {
        if (findEmployee(id) != NULL) {
            cout << "Employee " << id << " already exists. Not inserted.\n";
            return;
        }

        int index = hashFunction(id);
        Employee* newEmployee = new Employee(id, name, salary);

        if (table[index] == NULL) {
            table[index] = newEmployee;
        } else {
            Employee* current = table[index];
            while (current->next != NULL)
                current = current->next;
            current->next = newEmployee;
        }
        cout << "Inserted employee " << id << " at index " << index << ".\n";
    }

    void searchEmployee(int id) {
        Employee* found = findEmployee(id);
        if (found != NULL)
            cout << "Employee " << id << " found at index " << hashFunction(id)
                 << ": " << found->info() << "\n";
        else
            cout << "Employee " << id << " not found.\n";
    }

    void deleteEmployee(int id) {
        int index = hashFunction(id);
        Employee* current = table[index];
        Employee* previous = NULL;

        while (current != NULL && current->id != id) {
            previous = current;
            current = current->next;
        }

        if (current == NULL) {
            cout << "Employee " << id << " not found. Nothing deleted.\n";
            return;
        }

        if (previous == NULL)
            table[index] = current->next;
        else
            previous->next = current->next;

        delete current;
        cout << "Deleted employee " << id << " from index " << index << ".\n";
    }

    void updateEmployee(int id, string name, int salary) {
        Employee* found = findEmployee(id);
        if (found == NULL) {
            cout << "Employee " << id << " not found. Nothing updated.\n";
            return;
        }
        found->name = name;
        found->salary = salary;
        cout << "Updated employee " << id << ": " << found->info() << "\n";
    }

    void display() {
        cout << "\n----- Hash Table (Separate Chaining) -----\n";
        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << "Index " << i << ": ";
            Employee* current = table[i];
            while (current != NULL) {
                cout << current->info() << " -> ";
                current = current->next;
            }
            cout << "NULL\n";
        }
        cout << "\n";
    }

    void displayAllEmployees() {
        cout << "\n----- All Employee Records -----\n";
        int count = 0;
        for (int i = 0; i < TABLE_SIZE; i++) {
            Employee* current = table[i];
            while (current != NULL) {
                cout << current->info() << "  (index " << i << ")\n";
                count++;
                current = current->next;
            }
        }
        cout << "Total employees: " << count << "\n\n";
    }
};

int main() {
    EmployeeHashTable company;

    cout << "===== INSERTION =====\n";
    company.insertEmployee(301, "Ahmed",  85000);
    company.insertEmployee(311, "Sara",   92000);
    company.insertEmployee(321, "Ali",    78000);
    company.insertEmployee(302, "Hassan", 110000);
    company.insertEmployee(312, "Ayesha", 95000);
    company.insertEmployee(322, "Bilal",  70000);
    company.displayAllEmployees();
    company.display();

    cout << "===== SEARCHING =====\n";
    company.searchEmployee(312);
    company.searchEmployee(999);
    company.display();

    cout << "===== UPDATING =====\n";
    company.updateEmployee(321, "Ali Raza", 88000);
    company.updateEmployee(999, "None", 0);
    company.display();

    cout << "===== DELETION =====\n";
    company.deleteEmployee(311);
    company.deleteEmployee(999);
    company.display();
    company.displayAllEmployees();

    return 0;
}
