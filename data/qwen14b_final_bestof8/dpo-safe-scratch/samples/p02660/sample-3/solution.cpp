#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    ll n;
    cin >> n;

    int ans = 0;
    for(ll i = 2; i * i <= n; ++i){
        if(n % i == 0){
            ++ans;
            while(n % i == 0){
                n /= i;
            }
        }
    }
    if(n > 1) ++ans;

    cout << ans << "\n";

    return 0;
}
