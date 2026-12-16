#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    long long t;
    cin >> n >> t;
    vector<long long> v(n);
    for(auto &c:v) cin >> c;
    long long ans = 0;
    long long start = 0;
    for(int i=0;i<n;i++){
        if(v[i] >= start){
            ans += t;
            start = v[i]+t;
        }else{
            if(v[i] + t > start){
                ans += v[i] + t - start;
                start = v[i] + t;
            }
        }
    }
    cout << ans;
}
