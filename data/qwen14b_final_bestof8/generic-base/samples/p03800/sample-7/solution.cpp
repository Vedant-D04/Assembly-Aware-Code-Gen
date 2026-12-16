#include <iostream>
#include <string>

using namespace std;

int main() {
    int N;
    cin >> N;
    string s;
    cin >> s;

    string t(N, 'S');
    bool possible = true;

    for (int i = 0; i < N; ++i) {
        char left = t[i == 0 ? N - 1 : i - 1];
        char right = t[i == N - 1 ? 0 : i + 1];
        char response = s[i];

        if ((left == 'S' && right == 'S') || (left == 'W' && right == 'W')) {
            if (response == 'o') continue;
            else possible = false;
        } else {
            if (response == 'x') continue;
            else possible = false;
        }

        if (!possible) break;
    }

    if (!possible) {
        cout << "-1" << endl;
    } else {
        cout << t << endl;
    }

    return 0;
}
