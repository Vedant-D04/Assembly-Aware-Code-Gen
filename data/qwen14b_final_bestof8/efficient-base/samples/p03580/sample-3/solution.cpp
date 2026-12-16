#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    string s;
    cin >> N >> s;

    int ones = 0;
    int zeros = 0;
    int operations = 0;

    for (char c : s) {
        if (c == '0') {
            zeros++;
        } else {
            if (zeros > 0) {
                operations += min(ones, zeros);
                ones -= min(ones, zeros);
                zeros -= min(ones, zeros);
            }
            ones++;
        }
    }

    cout << operations << '\n';

    return 0;
}
