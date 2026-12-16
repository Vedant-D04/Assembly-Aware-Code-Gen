#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main() {
    int N;
    cin >> N;
    string s;
    cin >> s;

    vector<char> result(N, ' ');
    bool possible = true;

    // Try to assign 'S' (sheep) to the first animal
    result[0] = 'S';
    for (int i = 1; i < N; ++i) {
        if (s[i - 1] == 'o') {
            // If the answer is 'o', neighbors must be the same species
            result[i] = result[i - 1];
        } else {
            // If the answer is 'x', neighbors must be different species
            result[i] = (result[i - 1] == 'S') ? 'W' : 'S';
        }
    }

    // Check consistency for the last and first animal
    if (s[N - 1] == 'o' && result[N - 1] != result[0]) {
        possible = false;
    } else if (s[N - 1] == 'x' && result[N - 1] == result[0]) {
        possible = false;
    }

    // If the first assignment is not possible, try assigning 'W' (wolf) to the first animal
    if (!possible) {
        result.assign(N, ' ');
        result[0] = 'W';
        for (int i = 1; i < N; ++i) {
            if (s[i - 1] == 'o') {
                result[i] = result[i - 1];
            } else {
                result[i] = (result[i - 1] == 'S') ? 'W' : 'S';
            }
        }

        // Check consistency for the last and first animal again
        if (s[N - 1] == 'o' && result[N - 1] != result[0]) {
            possible = false;
        } else if (s[N - 1] == 'x' && result[N - 1] == result[0]) {
            possible = false;
        }
    }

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
