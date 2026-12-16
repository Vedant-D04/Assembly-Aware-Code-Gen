#include <iostream>
#include <string>
using namespace std;

int main() {
    string s, t;
    cin >> s >> t;
    
    int m = s.size(), n = t.size();
    long long i = 0, j = 0;
    
    while (j < n) {
        if (i % m == 0 && s[0] == t[j]) {
            j++;
        }
        i++;
    }
    
    if (j == n) {
        cout << i;
    } else {
        cout << -1;
    }
    
    return 0;
}
