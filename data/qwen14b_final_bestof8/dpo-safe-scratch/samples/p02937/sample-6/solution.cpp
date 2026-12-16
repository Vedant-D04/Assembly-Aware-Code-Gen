#include <iostream>
#include <string>
using namespace std;

int main() {
    string s, t;
    cin >> s >> t;
    
    long long n = s.size();
    long long m = t.size();
    
    long long j = 0;
    for (long long i = 0; i < n * 1000000000LL && j < m; ++i) {
        if (s[i % n] == t[j]) {
            ++j;
        }
    }
    
    if (j == m) {
        cout << (j + n - 1) / n;
    } else {
        cout << -1;
    }
    
    return 0;
}
