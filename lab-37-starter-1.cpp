// COMSC-210-5293 | Lab 38 | Yuyi Chen

#include <iostream>
#include <string>
#include <fstream>
#include <map>
#include <list>
using namespace std;

const int HASH_SIZE = 101;
const int DISPLAY_LIMIT = 100;

// Function prototypes
int gen_hash_index(string);
void displayMenu();
void printHashTable(const map<int, list<string>>&);
bool searchKey(const map<int, list<string>>&, string);
void addKey(map<int, list<string>>&, string);
void removeKey(map<int, list<string>>&, string);
void modifyKey(map<int, list<string>>&, string, string);

int main() {
    // Open the data file
    ifstream fin("lab-37-data-3.txt");

    if (!fin) {
        cout << "Error opening file." << endl;
        return 1;
    }

    // Create the hash table
    map<int, list<string>> hash_table;

    string code, newCode;

    // Read each code and insert it into the hash table
    while (fin >> code) {
        int index = gen_hash_index(code);
        hash_table[index].push_back(code);
    }

    fin.close();

    int choice;

    // Repeat the menu until the user chooses to exit
    do {
        displayMenu();

        if (!(cin >> choice))
            break;

        switch (choice) {
            case 1:
                printHashTable(hash_table);
                break;

            case 2:
                cout << "Enter a key to search for: ";
                cin >> code;

                if (searchKey(hash_table, code))
                    cout << "Key found." << endl;
                else
                    cout << "Key not found." << endl;

                break;

            case 3:
                cout << "Enter a key to add: ";
                cin >> code;

                addKey(hash_table, code);

                break;

            case 4:
                cout << "Enter a key to remove: ";
                cin >> code;

                removeKey(hash_table, code);

                break;

            case 5:
                cout << "Enter a key to modify: ";
                cin >> code;

                cout << "Enter the new key: ";
                cin >> newCode;

                modifyKey(hash_table, code, newCode);

                break;

            case 6:
                cout << "Goodbye!" << endl;
                break;

            default:
                cout << "Invalid choice. Please try again." << endl;
        }
    } while (choice != 6);

    return 0;
}

// gen_hash_index() generates a hash index for a string
// arguments: string to calculate
// returns: hash index
int gen_hash_index(string code) {
    int sum = 0;

    for (char ch : code) {
        sum += (int) ch;
    }

    return sum % HASH_SIZE;
}

// displayMenu() displays the menu options
// arguments: none
// returns: none
void displayMenu() {
    cout << "\nHash Table Menu" << endl;
    cout << "1. Print the first 100 entries" << endl;
    cout << "2. Search for a key" << endl;
    cout << "3. Add a key" << endl;
    cout << "4. Remove a key" << endl;
    cout << "5. Modify a key" << endl;
    cout << "6. Exit" << endl;
    cout << "Enter your choice: ";
}

// printHashTable() displays the first 100 map entries
// arguments: hash table
// returns: none
void printHashTable(const map<int, list<string>>& hash_table) {
    int count = 0;

    for (const auto& entry : hash_table) {
        if (count == DISPLAY_LIMIT)
            break;

        cout << entry.first << ": ";

        for (const string& value : entry.second) {
            cout << value << " ";
        }

        cout << endl;
        count++;
    }
}

// searchKey() searches for a key in the hash table
// arguments: hash table and key to search for
// returns: true if the key is found, false otherwise
bool searchKey(const map<int, list<string>>& hash_table, string key) {
    int index = gen_hash_index(key);

    if (hash_table.find(index) == hash_table.end())
        return false;

    for (const string& value : hash_table.at(index)) {
        if (value == key)
            return true;
    }

    return false;
}

// addKey() adds a new key to the hash table
// arguments: hash table and key to add
// returns: none
void addKey(map<int, list<string>>& hash_table, string key) {
    if (searchKey(hash_table, key)) {
        cout << "Key already exists." << endl;
        return;
    }

    int index = gen_hash_index(key);

    hash_table[index].push_back(key);

    cout << "Key added successfully." << endl;
}

// removeKey() removes a key from the hash table
// arguments: hash table and key to remove
// returns: none
void removeKey(map<int, list<string>>& hash_table, string key) {
    if (!searchKey(hash_table, key)) {
        cout << "Key not found." << endl;
        return;
    }

    int index = gen_hash_index(key);

    hash_table[index].remove(key);

    if (hash_table[index].empty())
        hash_table.erase(index);

    cout << "Key removed successfully." << endl;
}

// modifyKey() modifies an existing key in the hash table
// arguments: hash table, old key, and new key
// returns: none
void modifyKey(map<int, list<string>>& hash_table, string oldKey, string newKey) {
    if (!searchKey(hash_table, oldKey)) {
        cout << "Key not found." << endl;
        return;
    }

    if (searchKey(hash_table, newKey)) {
        cout << "New key already exists." << endl;
        return;
    }

    int oldIndex = gen_hash_index(oldKey);
    int newIndex = gen_hash_index(newKey);

    hash_table[oldIndex].remove(oldKey);

    if (hash_table[oldIndex].empty())
        hash_table.erase(oldIndex);

    hash_table[newIndex].push_back(newKey);

    cout << "Key modified successfully." << endl;
}

/* 
These targets are present in the dataset and can be used for testing:
536B9DFC93AF
1DA9D64D02A0
666D109AA22E
E1D2665B21EA
*/
