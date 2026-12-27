
#include <iostream>
using namespace std;

class HashTable {
    struct Node {
        int key;
        int status; 
     
    };

    Node table[11];

    int hashFunction(int key, int i) {
        return (key % 11 + i * i) % 11;
    }

public:
    HashTable() {
        for (int i = 0; i < 11; i++) {
            table[i].key = -1;
            table[i].status = 0;
        }
    }

    
    int search(int key) {
        for (int i = 0; i < 11; i++) {
            int index = hashFunction(key, i);

            
            if (table[index].status == 0)
                return -1;

            if (table[index].status == 1 &&
                table[index].key == key) {
                return index;
            }
        }

        return -1;
    }

    // Insert a new key
    void insert(int key) {

        
        if (search(key) != -1) {
            cout << key << " already exists!\n";
            return;
        }

        int deletedIndex = -1;

        for (int i = 0; i < 11; i++) {
            int index = hashFunction(key, i);

            if (table[index].status == 2 &&
                deletedIndex == -1) {
                deletedIndex = index;
            }

            if (table[index].status == 0) {

                
                if (deletedIndex != -1)
                    index = deletedIndex;

                table[index].key = key;
                table[index].status = 1;

                cout << key << " inserted at index "
                     << index << endl;
                return;
            }
        }

        // If no EMPTY position was found,
        // reuse a deleted position if available
        if (deletedIndex != -1) {
            table[deletedIndex].key = key;
            table[deletedIndex].status = 1;

            cout << key << " inserted at index "
                 << deletedIndex << endl;
        }
        else {
            cout << "Hash table is full!\n";
        }
    }

    void remove(int key) {
        int index = search(key);

        if (index == -1) {
            cout << key << " not found for deletion.\n";
            return;
        }

        table[index].status = 2;

        cout << key << " deleted successfully.\n";
    }


    void display() {
        cout << "\nFINAL HASH TABLE\n";

        for (int i = 0; i < 11; i++) {
            cout << "Index " << i << " : ";

            if (table[i].status == 0)
                cout << "EMPTY";

            else if (table[i].status == 1)
                cout << table[i].key << " OCCUPIED";

            else
                cout << "DELETED";

            cout << endl;
        }
    }
};

int main() {
    HashTable ht;

    ht.insert(22);
    ht.insert(33);
    ht.insert(44);
    ht.insert(55);
    ht.insert(66);
    ht.insert(77);

    cout << "\nInitial Searches:\n";

    cout << "55: " << ht.search(55) << endl;
    cout << "77: " << ht.search(77) << endl;

    
    ht.remove(33);


    cout << "\nSearch 66: ";
    cout << ht.search(66) << endl;

    ht.insert(88);

    
    ht.insert(55);

 
    ht.remove(44);

  
    ht.insert(99);

    ht.display();

    return 0;
}

