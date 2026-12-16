#include <iostream>
#include <string>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    string s;
    cin >> N >> s;

    string t(N, ' ');
    bool valid = true;

    // Check the first two animals
    if ((s[0] == 'o' && s[N-1] != s[1]) || (s[0] == 'x' && s[N-1] == s[1])) {
        valid = false;
    } else {
        t[0] = (s[0] == 'o') ? 'S' : 'W';
    }

    // Check the rest of the animals
    for (int i = 1; i < N; ++i) {
        if ((s[i] == 'o' && t[i-1] != t[(i+1)%N]) || (s[i] == 'x' && t[i-1] == t[(i+1)%N])) {
            valid = false;
            break;
        } else {
            t[i] = (t[i-1] == 'S') ? 'W' : 'S';
        }
    }

    if (!valid) {
        cout << "-1\n";
    } else {
        cout << t << "\n";
    }

    return 0;
}
