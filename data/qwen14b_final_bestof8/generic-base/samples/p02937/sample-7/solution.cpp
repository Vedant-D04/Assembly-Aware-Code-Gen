#include <iostream>
#include <string>
using namespace std;

int main() {
    string s, t;
    cin >> s >> t;
    
    int n = s.size(), m = t.size();
    long long pos = 0;
    int ti = 0;
    
    while (ti < m) {
        bool found = false;
        for (int i = 0; i < n && ti < m; ++i) {
            if (s[i] == t[ti]) {
                ++ti;
                found = true;
            }
        }
        if (!found) {
            cout << -1 << endl;
            return 0;
        }
        ++pos;
    }
    
    cout << pos * n << endl;
    return 0;
}
