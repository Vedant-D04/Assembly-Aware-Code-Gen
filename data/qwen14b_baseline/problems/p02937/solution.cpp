#include <iostream>
#include <string>
using namespace std;

int main() {
    string s, t;
    cin >> s >> t;
    
    long long n = s.size();
    long long m = t.size();
    
    long long i = 0, j = 0;
    while (i < m && j < n) {
        if (s[j] == t[i]) {
            i++;
        }
        j++;
    }
    
    if (i == m) {
        cout << j;
    } else {
        cout << -1;
    }
    
    return 0;
}
