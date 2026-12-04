// COMSC-210-5293 | Lab 37 | Yuyi Chen

#include <iostream>
#include <string>
#include <fstream>
using namespace std;

// Function prototypes
int sum_ascii(string);

int main() {
    // Open the data file
    ifstream fin("lab-37-data-3.txt");

    if (!fin) {
        cout << "Error opening file." << endl;
        return 1;
    }

    string code;
    int grandTotal = 0;

    // Read each code and calculate the grand total
    while (fin >> code) {
        grandTotal += sum_ascii(code);
    }

    fin.close();

    cout << "Grand total: " << grandTotal << endl;

    return 0;
}

// sum_ascii() calculates the sum of ASCII values in a string
// arguments: string to calculate
// returns: sum of ASCII values
int sum_ascii(string code) {
    int sum = 0;

    for (char ch : code) {
        sum += (int) ch;
    }

    return sum;
}

/* 
These targets are present in the dataset and can be used for testing:
536B9DFC93AF
1DA9D64D02A0
666D109AA22E
E1D2665B21EA
*/
