#include <iostream>
#include <string>
using namespace std;

int main() {
    string s, t;
    cin >> s >> t;
    
    long long n = s.size();
    long long m = t.size();
    
    long long j = 0;
    for (long long i = 0; i < m && j < n * 100; ++i) {
        while (j < n * 100 && s[j % n] != t[i]) {
            ++j;
        }
        if (j < n * 100) {
            ++j;
        }
    }
    
    if (j >= n * 100) {
        cout << "-1";
    } else {
        cout << j;
    }
    
    return 0;
}
