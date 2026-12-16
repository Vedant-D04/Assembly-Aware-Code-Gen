#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;
    int n = s.size();
    bool result = (s[0] == s[n-1]) ^ (n % 2);
    printf("%s\n", result ? "First" : "Second");
    return 0;
}
