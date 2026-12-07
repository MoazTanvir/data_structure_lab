#include <iostream>
#include <string>
using namespace std;

const int TABLE_SIZE = 10;

class Book {
public:
    int id;
    string title;
    string author;
    Book* next;

    Book(int id, string title, string author) {
        this->id = id;
        this->title = title;
        this->author = author;
        next = NULL;
    }

    string info() {
        return "[" + to_string(id) + ", " + title + ", " + author + "]";
    }
};

class BookHashTable {
private:
    Book* table[TABLE_SIZE];

    int hashFunction(int id) {
        return id % TABLE_SIZE;
    }

    Book* findBook(int id) {
        Book* current = table[hashFunction(id)];
        while (current != NULL) {
            if (current->id == id)
                return current;
            current = current->next;
        }
        return NULL;
    }

public:
    BookHashTable() {
        for (int i = 0; i < TABLE_SIZE; i++)
            table[i] = NULL;
    }

    ~BookHashTable() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            Book* current = table[i];
            while (current != NULL) {
                Book* temp = current;
                current = current->next;
                delete temp;
            }
        }
    }

    void insertBook(int id, string title, string author) {
        if (findBook(id) != NULL) {
            cout << "Book " << id << " already exists. Not inserted.\n";
            return;
        }

        int index = hashFunction(id);
        Book* newBook = new Book(id, title, author);

        if (table[index] == NULL) {
            table[index] = newBook;
        } else {
            Book* current = table[index];
            while (current->next != NULL)
                current = current->next;
            current->next = newBook;
        }
        cout << "Inserted book " << id << " at index " << index << ".\n";
    }

    void searchBook(int id) {
        Book* found = findBook(id);
        if (found != NULL)
            cout << "Book " << id << " found at index " << hashFunction(id)
                 << ": " << found->info() << "\n";
        else
            cout << "Book " << id << " not found.\n";
    }

    void deleteBook(int id) {
        int index = hashFunction(id);
        Book* current = table[index];
        Book* previous = NULL;

        while (current != NULL && current->id != id) {
            previous = current;
            current = current->next;
        }

        if (current == NULL) {
            cout << "Book " << id << " not found. Nothing deleted.\n";
            return;
        }

        if (previous == NULL)
            table[index] = current->next;
        else
            previous->next = current->next;

        delete current;
        cout << "Deleted book " << id << " from index " << index << ".\n";
    }

    void updateBook(int id, string title, string author) {
        Book* found = findBook(id);
        if (found == NULL) {
            cout << "Book " << id << " not found. Nothing updated.\n";
            return;
        }
        found->title = title;
        found->author = author;
        cout << "Updated book " << id << ": " << found->info() << "\n";
    }

    void display() {
        cout << "\n----- Hash Table (Separate Chaining) -----\n";
        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << "Index " << i << ": ";
            Book* current = table[i];
            while (current != NULL) {
                cout << current->info() << " -> ";
                current = current->next;
            }
            cout << "NULL\n";
        }
        cout << "\n";
    }

    void displayAllIds() {
        cout << "\n----- All Book IDs by Hash Index -----\n";
        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << "Index " << i << ": ";
            Book* current = table[i];
            if (current == NULL)
                cout << "(empty)";
            while (current != NULL) {
                cout << current->id;
                if (current->next != NULL)
                    cout << " -> ";
                current = current->next;
            }
            cout << "\n";
        }
        cout << "\n";
    }
};

int main() {
    BookHashTable library;

    cout << "===== INSERTION =====\n";
    library.insertBook(201, "Data Structures",         "Mark Allen");
    library.insertBook(211, "C++ Programming",         "Bjarne");
    library.insertBook(221, "Database Systems",        "Elmasri");
    library.insertBook(202, "Computer Networks",       "Tanenbaum");
    library.insertBook(212, "Operating Systems",       "Galvin");
    library.insertBook(222, "Artificial Intelligence", "Russell");
    library.insertBook(203, "Discrete Mathematics",    "Rosen");
    library.display();
    library.displayAllIds();

    cout << "===== SEARCHING =====\n";
    library.searchBook(212);
    library.searchBook(999);
    library.display();

    cout << "===== UPDATING =====\n";
    library.updateBook(211, "C++ Primer", "Lippman");
    library.updateBook(999, "None", "None");
    library.display();

    cout << "===== DELETION =====\n";
    library.deleteBook(221);
    library.deleteBook(999);
    library.display();
    library.displayAllIds();

    return 0;
}
