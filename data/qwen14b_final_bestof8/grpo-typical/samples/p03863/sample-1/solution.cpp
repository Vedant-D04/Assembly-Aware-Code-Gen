#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;
    bool takahashi_wins = (s[0] != s.back()) && (s.length() & 1);
    cout << (takahashi_wins ? "First" : "Second") << endl;
    return 0;
}
