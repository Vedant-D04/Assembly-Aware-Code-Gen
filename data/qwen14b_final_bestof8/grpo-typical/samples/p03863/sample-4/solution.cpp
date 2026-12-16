#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;
    // Simplified condition to check the winner
    bool takahashi_wins = (s[0] != s.back()) ^ (s.length() & 1);
    printf("%s\n", takahashi_wins ? "First" : "Second");
    return 0;
}
