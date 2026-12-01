// Data Structure Lab - Lab 10: Hash Functions
// Task 4: Online Shopping Order Management System
// Hash Table (size 10) with Linear Probing - Insertion only

#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

// One record stored in the hash table
class Record {
public:
    int id;
    string field1;
    string field2;
    bool occupied;

    Record() : id(0), field1(""), field2(""), occupied(false) {}
};

// Hash Table using array + Linear Probing
class HashTable {
private:
    Record* table;
    int size;
    int count;

    // Hash Function: Order ID % Table Size
    int hashFunction(int id) {
        return id % size;
    }

public:
    HashTable(int s) {
        size = s;
        count = 0;
        table = new Record[size];
    }

    ~HashTable() {
        delete[] table;
    }

    // Insert a record using Linear Probing
    void insert(int id, string f1, string f2) {
        if (count == size) {
            cout << "Table is full! Cannot insert " << id << endl;
            return;
        }

        int index = hashFunction(id);
        cout << "Order ID " << id << " -> Hash Index = " << id << " % " << size
             << " = " << index;

        int probes = 0;
        while (table[index].occupied) {
            cout << "\n   Collision at index " << index << ", moving to next slot...";
            index = (index + 1) % size;   // linear probing (wraps around)
            probes++;
        }

        table[index].id = id;
        table[index].field1 = f1;
        table[index].field2 = f2;
        table[index].occupied = true;
        count++;

        if (probes > 0)
            cout << "\n   Inserted at index " << index << " (after " << probes << " probe(s))" << endl;
        else
            cout << "  -> Inserted at index " << index << endl;
    }

    // Display the final hash table
    void display() {
        cout << "\n----- Final Hash Table: Customer Orders -----\n";
        cout << left << setw(8) << "Index"
             << setw(18) << "Order ID"
             << setw(26) << "Customer Name"
             << setw(26) << "Product Name" << endl;
        cout << string(78, '-') << endl;

        for (int i = 0; i < size; i++) {
            cout << left << setw(8) << i;
            if (table[i].occupied) {
                cout << setw(18) << table[i].id
                     << setw(26) << table[i].field1
                     << setw(26) << table[i].field2 << endl;
            } else {
                cout << setw(18) << "---"
                     << setw(26) << "---"
                     << setw(26) << "---" << endl;
            }
        }
        cout << string(78, '-') << endl;
    }
};

int main() {
    cout << "==================== Task 4: Online Shopping Order Management System ====================\n\n";
    HashTable h(10);

    h.insert(501, "Ali", "Laptop");
    h.insert(511, "Ahmed", "Mobile");
    h.insert(521, "Sara", "Headphones");
    h.insert(506, "Bilal", "Keyboard");
    h.insert(516, "Ayesha", "Mouse");
    h.insert(526, "Hassan", "Monitor");
    h.insert(508, "Fatima", "Printer");
    h.insert(518, "Usman", "Tablet");

    h.display();
    return 0;
}
