
#include <iostream>
#include <string>
using namespace std;

class Node {
public:
    int appNo;
    string name;
    Node* next;

    Node(int n, string s) {
        appNo = n;
        name = s;
        next = NULL;
    }
};

class HashTable {
    Node* table[10];

    int hashFunction(int key) {
        return key % 10;
    }

public:
    HashTable() {
        for (int i = 0; i < 10; i++)
            table[i] = NULL;
    }

  
    void insert(int key, string name) {
        int index = hashFunction(key);
        Node* temp = table[index];

       
        while (temp != NULL) {
            if (temp->appNo == key) {
                cout << key << " already exists!\n";
                return;
            }
            temp = temp->next;
        }

        Node* newNode = new Node(key, name);

        // If linked list is empty
        if (table[index] == NULL) {
            table[index] = newNode;
        }
        else {
            // Insert at end
            temp = table[index];

            while (temp->next != NULL) {
                temp = temp->next;
            }

            temp->next = newNode;
        }

        cout << key << " inserted successfully.\n";
    }

    void search(int key) {
        int index = hashFunction(key);
        Node* temp = table[index];

        while (temp != NULL) {
            if (temp->appNo == key) {
                cout << "Found: Application No = "
                     << temp->appNo
                     << ", Student = " << temp->name << endl;
                return;
            }

            temp = temp->next;
        }

        cout << key << " not found.\n";
    }

   
    void remove(int key) {
        int index = hashFunction(key);

        Node* temp = table[index];
        Node* previous = NULL;

        while (temp != NULL) {

            if (temp->appNo == key) {

             
                if (previous == NULL) {
                    table[index] = temp->next;
                }

                
                else {
                    previous->next = temp->next;
                }

                delete temp;

                cout << key << " deleted successfully.\n";
                return;
            }

            previous = temp;
            temp = temp->next;
        }

        cout << key << " not found for deletion.\n";
    }

    void display() {
        cout << "\nFINAL HASH TABLE\n";

        for (int i = 0; i < 10; i++) {
            cout << i << " : ";

            Node* temp = table[i];

            if (temp == NULL) {
                cout << "EMPTY";
            }

            while (temp != NULL) {
                cout << "[" << temp->appNo
                     << ", " << temp->name << "]";

                if (temp->next != NULL)
                    cout << " -> ";

                temp = temp->next;
            }

            cout << endl;
        }
    }

    ~HashTable() {
        for (int i = 0; i < 10; i++) {
            Node* temp = table[i];

            while (temp != NULL) {
                Node* nextNode = temp->next;
                delete temp;
                temp = nextNode;
            }
        }
    }
};

int main() {
    HashTable ht;

    // 1. Insert all applications
    ht.insert(27, "Ali");
    ht.insert(37, "Sara");
    ht.insert(17, "Ahmed");
    ht.insert(42, "Hina");
    ht.insert(52, "Zain");
    ht.insert(62, "Ayesha");
    ht.insert(34, "Usman");
    ht.insert(44, "Fatima");
    ht.insert(54, "Hamza");
    ht.insert(24, "Maryam");

    cout << "\nInitial Searches:\n";
    ht.search(62);
    ht.search(72);

  
    ht.remove(27);
    ht.remove(54);

 
    ht.insert(47, "Daniyal");

 
    cout << "\nSearch After Modifications:\n";
    ht.search(37);
    ht.search(54);
    ht.search(47);

  
    ht.display();

    return 0;
}

