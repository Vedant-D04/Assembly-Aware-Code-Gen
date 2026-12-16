#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;
    bool takahashiWins = (s[0] != s.back()) ^ (s.length() & 1);
    cout << (takahashiWins ? "First" : "Second") << endl;
    return 0;
}
