#include <iostream>
#include <string>
using namespace std;

int main() {
    int N;
    cin >> N;
    string s;
    cin >> s;

    string result(N, ' ');
    bool possible = true;

    for (int i = 0; i < N && possible; ++i) {
        char prev = (i == 0) ? s[N - 1] : s[i - 1];
        char next = (i == N - 1) ? s[0] : s[i + 1];

        if (result[i] == ' ') {
            if (s[i] == 'o') {
                if (prev == 'o' && next == 'o') {
                    result[i] = 'S';
                } else if (prev == 'x' && next == 'x') {
                    result[i] = 'W';
                } else {
                    possible = false;
                }
            } else { // s[i] == 'x'
                if (prev == 'o' && next == 'o') {
                    result[i] = 'W';
                } else if (prev == 'x' && next == 'x') {
                    result[i] = 'S';
                } else {
                    possible = false;
                }
            }
        }

        if (!possible) continue;

        if (i > 0) {
            if ((result[i] == 'S' && result[i - 1] != 'S') || (result[i] == 'W' && result[i - 1] != 'W')) {
                possible = false;
            }
        }

        if (i < N - 1) {
            if ((result[i] == 'S' && result[i + 1] != 'S') || (result[i] == 'W' && result[i + 1] != 'W')) {
                possible = false;
            }
        }
    }

    if (possible) {
        cout << result << endl;
    } else {
        cout << -1 << endl;
    }

    return 0;
}
