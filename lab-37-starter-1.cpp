// COMSC-210-5293 | Lab 37 | Yuyi Chen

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

int main() {
    // Open the data file
    ifstream fin("lab-37-data-3.txt");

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

    // Display the first 100 map entries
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

    cout << "Total map entries: " << hash_table.size() << endl;
    cout << "Displayed entries: " << count << endl;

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

/* 
These targets are present in the dataset and can be used for testing:
536B9DFC93AF
1DA9D64D02A0
666D109AA22E
E1D2665B21EA
*/
