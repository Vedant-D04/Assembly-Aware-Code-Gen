#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    string s;
    cin >> N >> s;

    int count = 0;
    for (int i = 0; i + 2 < N; ++i) {
        if (s[i] == '1' && s[i + 1] == '0' && s[i + 2] == '1') {
            ++count;
            s[i] = '0';
            s[i + 2] = '0';
            s[i + 1] = '1';
            // Move the pointer back to check for potential new operations
            if (i > 0) --i;
        }
    }

    cout << count << '\n';

    return 0;
}
