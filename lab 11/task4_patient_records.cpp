#include <iostream>
#include <string>
using namespace std;

const int TABLE_SIZE = 10;

class Patient {
public:
    int id;
    string name;
    int age;
    string doctor;
    Patient* next;

    Patient(int id, string name, int age, string doctor) {
        this->id = id;
        this->name = name;
        this->age = age;
        this->doctor = doctor;
        next = NULL;
    }

    string info() {
        return "[" + to_string(id) + ", " + name + ", " +
               to_string(age) + ", " + doctor + "]";
    }
};

class PatientHashTable {
private:
    Patient* table[TABLE_SIZE];

    int hashFunction(int id) {
        return id % TABLE_SIZE;
    }

    Patient* findPatient(int id) {
        Patient* current = table[hashFunction(id)];
        while (current != NULL) {
            if (current->id == id)
                return current;
            current = current->next;
        }
        return NULL;
    }

public:
    PatientHashTable() {
        for (int i = 0; i < TABLE_SIZE; i++)
            table[i] = NULL;
    }

    ~PatientHashTable() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            Patient* current = table[i];
            while (current != NULL) {
                Patient* temp = current;
                current = current->next;
                delete temp;
            }
        }
    }

    void insertPatient(int id, string name, int age, string doctor) {
        if (findPatient(id) != NULL) {
            cout << "Patient " << id << " already exists. Not inserted.\n";
            return;
        }

        int index = hashFunction(id);
        Patient* newPatient = new Patient(id, name, age, doctor);

        if (table[index] == NULL) {
            table[index] = newPatient;
        } else {
            Patient* current = table[index];
            while (current->next != NULL)
                current = current->next;
            current->next = newPatient;
        }
        cout << "Inserted patient " << id << " at index " << index << ".\n";
    }

    void searchPatient(int id) {
        Patient* found = findPatient(id);
        if (found != NULL)
            cout << "Patient " << id << " found at index " << hashFunction(id)
                 << ": " << found->info() << "\n";
        else
            cout << "Patient " << id << " not found.\n";
    }

    void deletePatient(int id) {
        int index = hashFunction(id);
        Patient* current = table[index];
        Patient* previous = NULL;

        while (current != NULL && current->id != id) {
            previous = current;
            current = current->next;
        }

        if (current == NULL) {
            cout << "Patient " << id << " not found. Nothing deleted.\n";
            return;
        }

        if (previous == NULL)
            table[index] = current->next;
        else
            previous->next = current->next;

        delete current;
        cout << "Deleted patient " << id << " from index " << index << ".\n";
    }

    void updatePatient(int id, string name, int age, string doctor) {
        Patient* found = findPatient(id);
        if (found == NULL) {
            cout << "Patient " << id << " not found. Nothing updated.\n";
            return;
        }
        found->name = name;
        found->age = age;
        found->doctor = doctor;
        cout << "Updated patient " << id << ": " << found->info() << "\n";
    }

    void display() {
        cout << "\n----- Hash Table (Separate Chaining) -----\n";
        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << "Index " << i << ": ";
            Patient* current = table[i];
            while (current != NULL) {
                cout << current->info() << " -> ";
                current = current->next;
            }
            cout << "NULL\n";
        }
        cout << "\n";
    }

    void displayAllPatients() {
        cout << "\n----- All Patient Records -----\n";
        int count = 0;
        for (int i = 0; i < TABLE_SIZE; i++) {
            Patient* current = table[i];
            while (current != NULL) {
                cout << current->info() << "  (index " << i << ")\n";
                count++;
                current = current->next;
            }
        }
        cout << "Total patients: " << count << "\n\n";
    }
};

int main() {
    PatientHashTable hospital;

    cout << "===== INSERTION =====\n";
    hospital.insertPatient(401, "Ahmed",  35, "Dr. Khan");
    hospital.insertPatient(411, "Sara",   28, "Dr. Noor");
    hospital.insertPatient(421, "Ali",    52, "Dr. Iqbal");
    hospital.insertPatient(402, "Hassan", 41, "Dr. Khan");
    hospital.insertPatient(412, "Ayesha", 30, "Dr. Noor");
    hospital.insertPatient(422, "Bilal",  60, "Dr. Iqbal");
    hospital.insertPatient(403, "Fatima", 25, "Dr. Shah");
    hospital.displayAllPatients();
    hospital.display();

    cout << "===== SEARCHING =====\n";
    hospital.searchPatient(422);
    hospital.searchPatient(999);
    hospital.display();

    cout << "===== UPDATING =====\n";
    hospital.updatePatient(411, "Sara Khan", 29, "Dr. Shah");
    hospital.updatePatient(999, "None", 0, "None");
    hospital.display();

    cout << "===== DELETION =====\n";
    hospital.deletePatient(421);
    hospital.deletePatient(999);
    hospital.display();
    hospital.displayAllPatients();

    return 0;
}
