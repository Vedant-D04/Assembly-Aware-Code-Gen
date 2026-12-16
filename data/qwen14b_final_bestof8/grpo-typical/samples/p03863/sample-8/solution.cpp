#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;
    int n = s.length();
    bool takahashiWins = (s[0] != s[n-1]) && (n % 2 == 1);
    cout << (takahashiWins ? "First" : "Second") << endl;
    return 0;
}
