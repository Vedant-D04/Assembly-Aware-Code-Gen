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

    // Try assigning the first animal as a sheep
    result[0] = 'S';
    for (int i = 1; i < N; ++i) {
        if (s[i - 1] == 'o') {
            if (result[i - 1] == 'S') {
                result[i] = 'S';
            } else {
                result[i] = 'W';
            }
        } else {
            if (result[i - 1] == 'S') {
                result[i] = 'W';
            } else {
                result[i] = 'S';
            }
        }
    }

    // Check consistency for the last animal
    if (s[N - 1] == 'o') {
        if (result[N - 1] != result[0]) {
            possible = false;
        }
    } else {
        if (result[N - 1] == result[0]) {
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
