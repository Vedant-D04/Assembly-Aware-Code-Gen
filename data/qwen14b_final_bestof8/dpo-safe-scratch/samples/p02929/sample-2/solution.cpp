#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 1e9 + 7;

ll modPow(ll base, ll exp) {
    ll res = 1;
    while (exp > 0) {
        if (exp & 1) res = res * base % MOD;
        base = base * base % MOD;
        exp >>= 1;
    }
    return res;
}

ll fact[200005], invFact[200005];

void preCompute() {
    fact[0] = invFact[0] = 1;
    for (ll i = 1; i <= 200000; ++i) {
        fact[i] = fact[i - 1] * i % MOD;
        invFact[i] = modPow(fact[i], MOD - 2);
    }
}

ll nCr(ll n, ll r) {
    if (r > n) return 0;
    return fact[n] * invFact[r] % MOD * invFact[n - r] % MOD;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N;
    string S;
    cin >> N >> S;
    
    preCompute();
    
    vector<int> B, W;
    for(int i = 0; i < 2*N; ++i){
        if(S[i] == 'B') B.push_back(i);
        else W.push_back(i);
    }
    
    int b = B.size(), w = W.size();
    
    if(b != w){
        cout << "0\n";
        return 0;
    }
    
    ll ans = 0;
    
    for(int i = 0; i <= b; ++i){
        if((b - i) % 2 == 0){
            int j = (b - i) / 2;
            ans = (ans + nCr(b, i) * nCr(w, j)) % MOD;
        }
    }
    
    cout << ans << "\n";
    
    return 0;
}
