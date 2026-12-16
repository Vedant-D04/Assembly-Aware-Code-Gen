#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;
    int n = s.length();
    bool first_wins = (s[0] == s[n-1]) ^ (n % 2);
    cout << (first_wins ? "First" : "Second") << endl;
    return 0;
}
