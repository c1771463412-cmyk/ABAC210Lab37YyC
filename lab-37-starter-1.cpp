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

int main() {
    // Open the data file
    ifstream fin("lab-37-data.txt");

    if (!fin) {
        cout << "Error opening file." << endl;
        return 1;
    }

    // Create the hash table
    map<int, list<string>> hash_table;

    string code;

    // Read each code and insert it into the hash table
    while (fin >> code) {
        int index = gen_hash_index(code);
        hash_table[index].push_back(code);
    }

    fin.close();

    int choice;

    displayMenu();
    cin >> choice;

    switch (choice) {
        case 1:
            printHashTable(hash_table);
            break;
        default:
            cout << "Option not implemented yet." << endl;
    }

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

/* 
These targets are present in the dataset and can be used for testing:
536B9DFC93AF
1DA9D64D02A0
666D109AA22E
E1D2665B21EA
*/
