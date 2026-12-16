#include <iostream>
#include <string>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    string s;
    cin >> s;

    int operations = 0;
    for (int i = 0; i <= N - 3; ++i) {
        if (s[i] == '1' && s[i + 1] == '0' && s[i + 2] == '1') {
            ++operations;
            s[i] = '0';
            s[i + 2] = '0';
            s[i + 1] = '1';
        }
    }

    cout << operations << '\n';
    return 0;
}
