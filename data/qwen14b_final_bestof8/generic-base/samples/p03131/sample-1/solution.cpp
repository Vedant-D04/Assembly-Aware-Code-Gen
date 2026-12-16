#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    ll K, A, B;
    cin >> K >> A >> B;
    if(B <= A + 1){
        cout << K;
        return 0;
    }
    ll x = K / (A + 1);
    ll y = K % (A + 1);
    ll ans = x * (B - 1) + y;
    cout << ans;
}
