#include <iostream>
#include <string>
using namespace std;

int main() {
    string s, t;
    cin >> s >> t;
    
    int n = s.size(), m = t.size();
    long long pos = 0;
    bool found = false;
    
    for (int j = 0; j < m;) {
        found = false;
        for (int i = 0; i < n && !found; ++i) {
            if (s[i] == t[j]) {
                ++j;
                found = true;
            }
        }
        if (!found) {
            cout << -1;
            return 0;
        }
        ++pos;
    }
    
    cout << pos * n;
    return 0;
}
