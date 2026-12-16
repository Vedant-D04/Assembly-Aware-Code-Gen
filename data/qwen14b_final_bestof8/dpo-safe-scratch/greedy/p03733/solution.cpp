#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    long long t;
    cin >> n >> t;
    vector<long long> times(n);
    for(auto &x:times) cin >> x;
    long long ans = 0;
    for(int i=0;i<n;i++){
        if(i==0){
            ans += t;
        }
        else{
            if(times[i] - times[i-1] >= t){
                ans += t;
            }
            else{
                ans += (times[i] - times[i-1]);
            }
        }
    }
    cout << ans;
}
