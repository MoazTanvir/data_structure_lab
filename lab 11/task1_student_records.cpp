#include <iostream>
#include <string>
using namespace std;

const int TABLE_SIZE = 10;

class Student {
public:
    int id;
    string name;
    string department;
    Student* next;

    Student(int id, string name, string department) {
        this->id = id;
        this->name = name;
        this->department = department;
        next = NULL;
    }

    string info() {
        return "[" + to_string(id) + ", " + name + ", " + department + "]";
    }
};

class StudentHashTable {
private:
    Student* table[TABLE_SIZE];

    int hashFunction(int id) {
        return id % TABLE_SIZE;
    }

    Student* findStudent(int id) {
        Student* current = table[hashFunction(id)];
        while (current != NULL) {
            if (current->id == id)
                return current;
            current = current->next;
        }
        return NULL;
    }

public:
    StudentHashTable() {
        for (int i = 0; i < TABLE_SIZE; i++)
            table[i] = NULL;
    }

    ~StudentHashTable() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            Student* current = table[i];
            while (current != NULL) {
                Student* temp = current;
                current = current->next;
                delete temp;
            }
        }
    }

    void insertStudent(int id, string name, string department) {
        if (findStudent(id) != NULL) {
            cout << "Student " << id << " already exists. Not inserted.\n";
            return;
        }

        int index = hashFunction(id);
        Student* newStudent = new Student(id, name, department);

        if (table[index] == NULL) {
            table[index] = newStudent;
        } else {
            Student* current = table[index];
            while (current->next != NULL)
                current = current->next;
            current->next = newStudent;
        }
        cout << "Inserted student " << id << " at index " << index << ".\n";
    }

    void searchStudent(int id) {
        Student* found = findStudent(id);
        if (found != NULL)
            cout << "Student " << id << " found at index " << hashFunction(id)
                 << ": " << found->info() << "\n";
        else
            cout << "Student " << id << " not found.\n";
    }

    void deleteStudent(int id) {
        int index = hashFunction(id);
        Student* current = table[index];
        Student* previous = NULL;

        while (current != NULL && current->id != id) {
            previous = current;
            current = current->next;
        }

        if (current == NULL) {
            cout << "Student " << id << " not found. Nothing deleted.\n";
            return;
        }

        if (previous == NULL)
            table[index] = current->next;
        else
            previous->next = current->next;

        delete current;
        cout << "Deleted student " << id << " from index " << index << ".\n";
    }

    void updateStudent(int id, string name, string department) {
        Student* found = findStudent(id);
        if (found == NULL) {
            cout << "Student " << id << " not found. Nothing updated.\n";
            return;
        }
        found->name = name;
        found->department = department;
        cout << "Updated student " << id << ": " << found->info() << "\n";
    }

    int countAtIndex(int index) {
        int count = 0;
        Student* current = table[index];
        while (current != NULL) {
            count++;
            current = current->next;
        }
        return count;
    }

    void display() {
        cout << "\n----- Hash Table (Separate Chaining) -----\n";
        int total = 0;
        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << "Index " << i << ": ";
            Student* current = table[i];
            while (current != NULL) {
                cout << current->info() << " -> ";
                current = current->next;
            }
            cout << "NULL\n";
            total += countAtIndex(i);
        }

        cout << "\n----- Students Stored at Each Index -----\n";
        for (int i = 0; i < TABLE_SIZE; i++)
            cout << "Index " << i << ": " << countAtIndex(i) << " student(s)\n";
        cout << "Total students: " << total << "\n\n";
    }
};

int main() {
    StudentHashTable university;

    cout << "===== INSERTION =====\n";
    university.insertStudent(105, "Ali",    "CS");
    university.insertStudent(115, "Sara",   "AI");
    university.insertStudent(125, "Usman",  "SE");
    university.insertStudent(135, "Hina",   "DS");
    university.insertStudent(106, "Bilal",  "CS");
    university.insertStudent(116, "Ayesha", "AI");
    university.insertStudent(126, "Hamza",  "SE");
    university.display();

    cout << "===== SEARCHING =====\n";
    university.searchStudent(125);
    university.searchStudent(999);

    cout << "\n===== UPDATING =====\n";
    university.updateStudent(115, "Sara Malik", "CS");
    university.updateStudent(999, "Nobody", "NA");
    university.display();

    cout << "===== DELETION =====\n";
    university.deleteStudent(135);
    university.deleteStudent(999);
    university.display();

    return 0;
}
