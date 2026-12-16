#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    while (cin >> s && s != "#") {
        int n = s.size();
        int violations = 0;
        char prev = ' ';
        bool alternate = true;

        for (char c : s) {
            if (c == prev) continue;
            if (alternate) {
                alternate = false;
            } else {
                violations++;
                alternate = true;
            }
            prev = c;
        }

        cout << violations << '\n';
    }

    return 0;
}
