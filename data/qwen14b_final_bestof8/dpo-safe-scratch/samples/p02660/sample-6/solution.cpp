#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    ll n;
    cin >> n;
    vector<int> primes;
    for(int i = 2; i <= sqrt(n); ++i){
        if(n%i == 0){
            primes.push_back(i);
            while(n%i == 0){
                n /= i;
            }
        }
    }
    if(n > 1){
        primes.push_back(n);
    }
    int ans = 0;
    for(auto p: primes){
        int cnt = 0;
        ll pp = p;
        while(pp <= n){
            cnt += n/pp;
            pp *= p;
        }
        ans += cnt;
    }
    cout << ans << endl;
}
