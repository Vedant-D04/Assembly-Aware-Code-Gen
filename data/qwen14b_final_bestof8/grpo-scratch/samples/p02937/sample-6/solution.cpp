#include <iostream>
#include <string>
using namespace std;

int main() {
    string s, t;
    cin >> s >> t;
    
    long long n = s.size();
    long long m = t.size();
    
    // Check if t can be a subsequence of s repeated many times
    long long j = 0;
    for (long long i = 0; i < m && j < n; ++i) {
        while (j < n && s[j] != t[i]) {
            ++j;
        }
        if (j < n) {
            ++j;
        }
    }
    
    if (j == n) {
        cout << -1 << endl;
    } else {
        long long repeats = m / j;
        long long remainder = m % j;
        
        long long result = repeats * n;
        for (long long i = 0; i < remainder; ++i) {
            if (s[i] == t[repeats * j + i]) {
                ++result;
            } else {
                cout << -1 << endl;
                return 0;
            }
        }
        
        cout << result << endl;
    }
    
    return 0;
}
