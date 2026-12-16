#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;
    int n = s.length();
    bool condition = (n % 2 == 0) || (s[0] != s[n - 1]);
    cout << (condition ? "First" : "Second");
    return 0;
}
