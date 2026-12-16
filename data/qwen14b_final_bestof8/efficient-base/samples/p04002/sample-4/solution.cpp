#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll H, W, N;
    cin >> H >> W >> N;

    vector<ll> row(H+2, 0);
    vector<ll> col(W+2, 0);

    for(ll i = 0; i < N; ++i){
        ll a, b;
        cin >> a >> b;
        ++row[a];
        ++col[b];
    }

    vector<ll> ans(10, 0);

    for(ll i = 1; i <= H; ++i){
        for(ll j = 1; j <= W; ++j){
            if(row[i] == 0 || col[j] == 0) continue;

            ll top = min(i-1, 1LL);
            ll bottom = min(H-i, 1LL);
            ll left = min(j-1, 1LL);
            ll right = min(W-j, 1LL);

            ll total = (top + bottom + 1) * (left + right + 1);
            ll black_count = row[i] + col[j] - 1;

            ++ans[black_count];
        }
    }

    for(ll j = 0; j < 10; ++j){
        cout << ans[j] << '\n';
    }

    return 0;
}
