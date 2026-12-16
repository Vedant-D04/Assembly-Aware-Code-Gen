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
        char left = t[(i + N - 1) % N];
        char right = t[(i + 1) % N];
        char response = s[i];

        if ((left == right && response == 'x') || (left != right && response == 'o')) {
            possible = false;
            break;
        }

        if (response == 'x') {
            t[i] = (left == 'S' ? 'W' : 'S');
        }
    }

    if (!possible) {
        cout << "-1\n";
    } else {
        cout << t << "\n";
    }

    return 0;
}
