#include <iostream>
#include <string>
using namespace std;

int main() {
    int N;
    cin >> N;
    string s;
    cin >> s;

    // Initialize the result string with 'X' (undefined)
    string result(N, 'X');

    // Try to assign species starting with 'S' at position 0
    bool possible = true;
    for (int i = 0; i < N; ++i) {
        if (result[i] == 'X') {
            if (s[i] == 'o') {
                // If the answer is 'o', neighbors must be the same species
                result[i] = 'S';
                result[(i + 1) % N] = 'S';
                result[(i + N - 1) % N] = 'S';
            } else {
                // If the answer is 'x', neighbors must be different species
                result[i] = 'S';
                result[(i + 1) % N] = 'W';
                result[(i + N - 1) % N] = 'W';
            }
        }

        // Check consistency for the next position
        if (result[(i + 1) % N] != 'X') {
            if ((result[i] == result[(i + 1) % N] && s[i] == 'x') ||
                (result[i] != result[(i + 1) % N] && s[i] == 'o')) {
                possible = false;
                break;
            }
        }
    }

    // If not possible, try assigning species starting with 'W' at position 0
    if (!possible) {
        possible = true;
        result.assign(N, 'X');
        for (int i = 0; i < N; ++i) {
            if (result[i] == 'X') {
                if (s[i] == 'o') {
                    // If the answer is 'o', neighbors must be the same species
                    result[i] = 'W';
                    result[(i + 1) % N] = 'W';
                    result[(i + N - 1) % N] = 'W';
                } else {
                    // If the answer is 'x', neighbors must be different species
                    result[i] = 'W';
                    result[(i + 1) % N] = 'S';
                    result[(i + N - 1) % N] = 'S';
                }
            }

            // Check consistency for the next position
            if (result[(i + 1) % N] != 'X') {
                if ((result[i] == result[(i + 1) % N] && s[i] == 'x') ||
                    (result[i] != result[(i + 1) % N] && s[i] == 'o')) {
                    possible = false;
                    break;
                }
            }
        }
    }

    // Output the result
    if (!possible) {
        cout << "-1" << endl;
    } else {
        for (char c : result) {
            cout << c;
        }
        cout << endl;
    }

    return 0;
}
