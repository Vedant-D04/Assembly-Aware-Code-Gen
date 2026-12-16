#include <bits/stdc++.h>
using namespace std;

int main(){
    long long n;
    cin >> n;
    long long ans = 1e10;
    for(long long i = 1; i * i <= n; ++i){
        if(n % i == 0){
            long long j = n / i;
            ans = min(ans, max(to_string(i).size(), to_string(j).size()));
        }
    }
    cout << ans;
}
