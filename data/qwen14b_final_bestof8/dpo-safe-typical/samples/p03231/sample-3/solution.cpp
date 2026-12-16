#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

inline long long gcd(long long x, long long y) {
    while (y != 0) {
        long long temp = y;
        y = x % y;
        x = temp;
    }
    return x;
}

int main() {
    long long n, m;
    string s, t;
    cin >> n >> m >> s >> t;
    
    long long l = n / gcd(n, m) * m;
    long long g = gcd(n, m);
    bool j = true;
    
    for(long long i = 0; i < g; ++i) {
        if(s[i * l / m] != t[i * l / n]) {
            j = false;
            break;
        }
    }
    
    if(j) cout << l << '\n';
    else cout << -1 << '\n';
}
