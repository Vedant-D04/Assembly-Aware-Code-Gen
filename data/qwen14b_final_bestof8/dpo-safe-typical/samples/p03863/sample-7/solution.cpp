#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;
    bool firstWins = (s[0] != s.back()) || (s.length() & 1);
    printf(firstWins ? "First\n" : "Second\n");
    return 0;
}
