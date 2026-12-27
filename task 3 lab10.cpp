
#include <iostream>
using namespace std;

class HashTable {
    struct Node {
        int key;
        int status;
    };

    Node table[13];
    int collisions;

    int h1(int key) {
        return key % 13;
    }

    int h2(int key) {
        return 7 - (key % 7);
    }

    int hashFunction(int key, int i) {
        return (h1(key) + i * h2(key)) % 13;
    }

public:
    HashTable() {
        collisions = 0;

        for (int i = 0; i < 13; i++) {
            table[i].key = -1;
            table[i].status = 0;
        }
    }

    int search(int key) {
        for (int i = 0; i < 13; i++) {
            int index = hashFunction(key, i);

            if (table[index].status == 0)
                return -1;

            if (table[index].status == 1 &&
                table[index].key == key)
                return index;
        }

        return -1;
    }

    void insert(int key) {
        int deletedIndex = -1;
        int newCollisions = 0;

        for (int i = 0; i < 13; i++) {
            int index = hashFunction(key, i);

            if (table[index].status == 1 &&
                table[index].key == key) {
                cout << key << " already exists!\n";
                return;
            }

            if (table[index].status == 2 &&
                deletedIndex == -1) {
                deletedIndex = index;
            }

            if (table[index].status == 0) {
                if (deletedIndex != -1)
                    index = deletedIndex;

                table[index].key = key;
                table[index].status = 1;

                collisions += newCollisions;

                cout << key << " inserted at index "
                     << index << endl;
                return;
            }

            if (table[index].status == 1)
                newCollisions++;
        }

        if (deletedIndex != -1) {
            table[deletedIndex].key = key;
            table[deletedIndex].status = 1;

            collisions += newCollisions;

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

        for (int i = 0; i < 13; i++) {
            cout << "Index " << i << " : ";

            if (table[i].status == 0)
                cout << "EMPTY";
            else if (table[i].status == 1)
                cout << table[i].key << " OCCUPIED";
            else
                cout << "DELETED";

            cout << endl;
        }

        cout << "\nTotal Collisions = "
             << collisions << endl;
    }
};

int main() {
    HashTable ht;

    ht.insert(18);
    ht.insert(31);
    ht.insert(44);
    ht.insert(57);
    ht.insert(70);
    ht.insert(83);
    ht.insert(96);
    ht.insert(109);

    cout << "\nInitial Searches:\n";
    cout << "83: " << ht.search(83) << endl;
    cout << "120: " << ht.search(120) << endl;

    ht.remove(44);

    ht.insert(135);

    cout << "\nSearch After Modification:\n";
    cout << "135: " << ht.search(135) << endl;
    cout << "44: " << ht.search(44) << endl;

    ht.insert(148);

    ht.insert(83);

    ht.remove(57);

    ht.display();

    return 0;
}

