#include <iostream>
#include <string>
using namespace std;

int main() {
    long long n, m;
    string s, t;
    cin >> n >> m >> s >> t;
    
    long long l = n * m / __gcd(n, m);
    long long g = __gcd(n, m);
    bool j = true;
    
    for(long long i = 0; i < g && j; ++i) {
        if(s[i * l / m] != t[i * l / n]) {
            j = false;
        }
    }
    
    if(j) {
        cout << l << '\n';
    } else {
        cout << -1 << '\n';
    }
}
