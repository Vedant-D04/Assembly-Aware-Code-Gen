#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 1e9 + 7;

// Function to compute (a^b) % MOD
ll power(ll a, ll b) {
    ll res = 1;
    a %= MOD;
    while (b > 0) {
        if (b & 1) res = (res * a) % MOD;
        b >>= 1;
        a = (a * a) % MOD;
    }
    return res;
}

// Function to compute the factorial of n modulo MOD
ll fact(ll n) {
    ll res = 1;
    for (ll i = 2; i <= n; ++i) {
        res = (res * i) % MOD;
    }
    return res;
}

// Function to compute the inverse of x modulo MOD
ll inv(ll x) {
    return power(x, MOD - 2);
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N;
    string S;
    cin >> N >> S;
    
    vector<int> black(N + 1, 0), white(N + 1, 0);
    
    // Count the number of black and white squares up to position i
    for(int i=0;i<2*N;++i){
        if(S[i] == 'B'){
            black[i/2 + 1] = black[i/2] + 1;
            white[i/2 + 1] = white[i/2];
        } else {
            white[i/2 + 1] = white[i/2] + 1;
            black[i/2 + 1] = black[i/2];
        }
    }
    
    // Calculate the number of ways to make all squares white
    ll ans = 0;
    for(int i=0;i<=N;++i){
        if(black[i] == white[N]){
            int cnt = black[i];
            ll ways = fact(cnt) * fact(N - cnt) % MOD;
            ans = (ans + ways) % MOD;
        }
    }
    
    cout << ans << "\n";
    
    return 0;
}
