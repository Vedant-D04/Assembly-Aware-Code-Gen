#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main() {
    int N;
    cin >> N;
    string s;
    cin >> s;

    vector<char> species(N);
    bool isValid = true;

    // Check if the number of 'o' and 'x' is even
    int countO = 0, countX = 0;
    for (char c : s) {
        if (c == 'o') countO++;
        else countX++;
    }
    if (countO % 2 != 0 || countX % 2 != 0) {
        cout << "-1" << endl;
        return 0;
    }

    // Try to assign species
    for (int i = 0; i < N; ++i) {
        if (s[i] == 'o') {
            if ((i > 0 && species[i-1] == 'W') || (i < N-1 && species[i+1] == 'W')) {
                species[i] = 'W';
            } else {
                species[i] = 'S';
            }
        } else {
            if ((i > 0 && species[i-1] == 'S') || (i < N-1 && species[i+1] == 'S')) {
                species[i] = 'S';
            } else {
                species[i] = 'W';
            }
        }
    }

    // Check if the assignment is consistent
    for (int i = 0; i < N; ++i) {
        if (species[i] == 'S') {
            if ((i > 0 && species[i-1] == 'W') || (i < N-1 && species[i+1] == 'W')) {
                isValid = false;
                break;
            }
        } else {
            if ((i > 0 && species[i-1] == 'S') || (i < N-1 && species[i+1] == 'S')) {
                isValid = false;
                break;
            }
        }
    }

    if (!isValid) {
        cout << "-1" << endl;
    } else {
        for (char c : species) {
            cout << c;
        }
        cout << endl;
    }

    return 0;
}
