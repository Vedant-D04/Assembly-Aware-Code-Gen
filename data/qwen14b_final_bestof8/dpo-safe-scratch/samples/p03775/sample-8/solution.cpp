#include <bits/stdc++.h>
using namespace std;

int main(){
    long long n;
    cin >> n;
    long long ans = 1e9;
    for(long long i = 1; i * i <= n; ++i){
        if(n % i == 0){
            long long other = n / i;
            ans = min(ans, max((long long)to_string(i).size(), (long long)to_string(other).size()));
        }
    }
    cout << ans;
}
