#include <iostream>
#include <string>

using namespace std;

int main() {
    string s, t;
    cin >> s >> t;
    
    int m = s.size(), n = t.size();
    int i = 0, j = 0;
    
    while (j < n && i < m * 100) {
        if (t[j] == s[i % m]) {
            ++j;
        }
        ++i;
    }
    
    if (j == n) {
        cout << i;
    } else {
        cout << -1;
    }
    
    return 0;
}
