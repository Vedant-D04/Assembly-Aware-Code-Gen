#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    long long d;
    cin >> d;
    long long ans = 0;
    for(int i=1;i<=18;i++){
        long long tmp = pow(10,i);
        long long rev_tmp = pow(10,18-i);
        long long lo = max(0LL,d-tmp);
        long long hi = min(tmp-1LL,d-rev_tmp);
        for(long long n=max(lo,0LL);n<=hi;n++){
            string s = to_string(n+d);
            string t = to_string(n);
            reverse(t.begin(),t.end());
            if(s==t)ans++;
        }
    }
    cout << ans;
    return 0;
}
