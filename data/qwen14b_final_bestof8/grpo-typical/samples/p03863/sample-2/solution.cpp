#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;
    printf("%s\n", ((s[0] == s.back()) ^ (s.length() & 1)) ? "First" : "Second");
    return 0;
}
