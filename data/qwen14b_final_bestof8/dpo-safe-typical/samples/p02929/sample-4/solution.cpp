#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MOD = 1e9 + 7;

inline ll mul_mod(ll a, ll b) {
    return (a * b) % MOD;
}

inline ll add_mod(ll a, ll b) {
    return (a + b) % MOD;
}

inline ll sub_mod(ll a, ll b) {
    return ((a - b) + MOD) % MOD;
}

ll factorial_mod(int n) {
    ll result = 1;
    for (int i = 2; i <= n; ++i) {
        result = mul_mod(result, i);
    }
    return result;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N; cin >> N;
    char S[2 * N];
    for(int i = 0; i < 2 * N; ++i){
        cin >> S[i];
    }

    if(S[0] == 'W' || S[2 * N - 1] == 'W'){
        cout << 0 << '\n';
        return 0;
    }

    int B[2 * N];
    B[0] = 1;
    for(int i = 1; i < 2 * N; ++i){
        B[i] = (S[i - 1] == S[i]) ? -B[i - 1] : B[i - 1];
    }

    ll count = 1;
    ll ans = 1;
    for(int i = 1; i < 2 * N; ++i){
        if(B[i] == 1){
            count++;
        } else {
            ans = mul_mod(ans, count);
            count--;
        }
    }

    if(count != 0){
        cout << 0 << '\n';
        return 0;
    }

    ans = mul_mod(ans, factorial_mod(N));

    cout << ans << '\n';

    return 0;
}
