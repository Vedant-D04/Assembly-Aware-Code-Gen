#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MOD = 1e9 + 7;

ll modInverse(ll a, ll m)
{
    ll m0 = m;
    ll y = 0, x = 1;
    if (m == 1)
        return 0;
    while (a > 1)
    {
        ll q = a / m;
        ll t = m;
        m = a % m, a = t;
        t = y;
        y = x - q * y;
        x = t;
    }
    if (x < 0)
        x += m0;
    return x;
}

ll power(ll x, ll y)
{
    ll res = 1;
    x = x % MOD;
    while (y > 0)
    {
        if (y & 1)
            res = (res * x) % MOD;
        y = y >> 1;
        x = (x * x) % MOD;
    }
    return res;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int N;
    cin >> N;
    string s;
    cin >> s;
    vector<int> b(N+1), w(N+1);
    for(int i=0;i<2*N;i++){
        if(s[i]=='B'){
            if(i%2==0){
                b[i/2]++;
            } else {
                w[i/2]++;
            }
        } else {
            if(i%2==0){
                w[i/2]++;
            } else {
                b[i/2]++;
            }
        }
    }
    ll ans = 1;
    for(int i=0;i<N;i++){
        if(b[i]==0 && w[i]==0){
            continue;
        }
        if(b[i] == 0 || w[i] == 0){
            cout << "0\n";
            return 0;
        }
        ans *= power(2, b[i]*w[i]);
        ans %= MOD;
        b[i]--;
        w[i]--;
    }
    cout << ans << "\n";
}
