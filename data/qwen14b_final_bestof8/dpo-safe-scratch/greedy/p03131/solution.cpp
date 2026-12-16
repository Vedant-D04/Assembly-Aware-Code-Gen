#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    ll K,A,B;
    cin >> K >> A >> B;
    if(A >= B){
        cout << K+1;
        return 0;
    }
    ll ans = 0;
    ll cnt = 0;
    while(cnt < K){
        if(ans >= A){
            ans += B - A;
            cnt++;
        }
        else{
            ans++;
            cnt++;
        }
    }
    cout << ans;
}
