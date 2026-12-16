#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

long long gcd(long long x, long long y) {
    return (x % y) ? gcd(y, x % y) : y;
}

int main() {
    long long n, m;
    string s, t;
    cin >> n >> m >> s >> t;
    
    long long l = (n / gcd(n, m)) * m;
    long long g = gcd(n, m);
    bool isGood = true;
    
    for (long long i = 0; i < g; ++i) {
        if (s[i * l / m] != t[i * l / n]) {
            isGood = false;
            break;
        }
    }
    
    if (isGood) {
        cout << l << '\n';
    } else {
        cout << -1 << '\n';
    }
    
    return 0;
}
