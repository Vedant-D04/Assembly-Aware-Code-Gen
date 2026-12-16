#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n, m;
    string s, t;
    cin >> n >> m >> s >> t;
    
    long long l = n * m / __gcd(n, m);
    long long g = __gcd(n, m);
    
    // Precompute positions
    vector<long long> posS(g), posT(g);
    for(long long i = 0; i < g; ++i) {
        posS[i] = i * l / m;
        posT[i] = i * l / n;
    }
    
    bool j = true;
    for(long long i = 0; i < g; ++i) {
        if(s[posS[i]] != t[posT[i]]) {
            j = false;
            break;
        }
    }
    
    if(j) cout << l << '\n';
    else cout << -1 << '\n';
}
