#include <iostream>
#include <string>

using namespace std;

// Node structure for Separate Chaining (Key-Value pair)
class Node {
public:
    string key;
    string value;
    Node* next;

    Node(string k, string v) {
        key = k;
        value = v;
        next = NULL;
    }
};

class HashTable {
private:
    int size;
    Node** table; // 2D dimantional array

public:
    // Constructor
    HashTable(int s) {
        size = s;
        table = new Node*[size];
        for (int i = 0; i < size; i++) {
            table[i] = NULL;
        }
    }

    // Hash Function: simple one where I am just using the ascci of the word
    int hashFunction(string key) {
        int hashValue = 0;
        for (int i = 0; i < key.length(); i++) {
            hashValue += key[i];      //implect casting
        }
        return hashValue % size;   // to make sure iam never out of array size
    }

    // Insert or Update a Key-Value pair
    void insert(string key, string value) {
        // 1- Calculate Index
        int index = hashFunction(key);

        // Check if key already exists to update its value
        Node* current = table[index];
        while (current != NULL) {
            if (current->key == key) {
                current->value = value;
                return;
            }
            current = current->next;
        }

        // 2- Create New Node
        Node* newNode = new Node(key, value);
        // 3- next of Me --> Point to Prev (Head)
        newNode->next = table[index];
        // 4- Pointer[index] (Head) points to me
        table[index] = newNode;
    }

    // Search for a key and return its value
    string search(string key) {
        // 1- Calculate Index
        int index = hashFunction(key);
        Node* current = table[index];

        while (current != NULL) {
            if (current->key == key) {
                return current->value;
            }
            current = current->next;
        }
        return "Key Not found";
    }

    // Display the entire Hash Table
    void display() {
        for (int i = 0; i < size; i++) {
            Node* current = table[i];
            cout << "index " << i << " : ";
            while (current != NULL) {
                cout << current->key << ":" << current->value << " -> ";
                current = current->next;
            }
            cout << "NULL" << endl;
        }
    }

    // Destructor to free allocated memory
    ~HashTable() {
        for (int i = 0; i < size; i++) {
            Node* current = table[i];
            while (current != NULL) {
                Node* temp = current;
                current = current->next;
                delete temp;
            }
        }
        delete[] table;
    }
};

int main() {
    // Table size 10 matches the output ("bac" -> 98+97+99 = 294 % 10 = 4)
    HashTable a(10);

    cout << a.hashFunction("bac") << endl; // 4
    cout << a.hashFunction("aaa") << endl; // 1 (291 % 10)

    a.insert("name", "mina");
    a.insert("abc", "ahmed");
    a.insert("bac", "mark");
    a.insert("age", "30");

    cout << a.search("name") << endl; // mina
    cout << a.search("abc") << endl;  // ahmed
    cout << a.search("bac") << endl;  // mark
    cout << a.search("age") << endl;  // 30

    cout << "\n--- Full Table ---" << endl;
    a.display();

    return 0;
}

