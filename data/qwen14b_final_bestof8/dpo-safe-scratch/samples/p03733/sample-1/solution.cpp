#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    long long T;
    cin >> n >> T;
    vector<long long> times(n);
    for(auto &x:times) cin >> x;
    long long ans = 0;
    for(int i=0;i<n;i++){
        if(i==0){
            ans+=T;
        }
        else{
            long long diff = times[i] - times[i-1];
            if(diff >= T){
                ans+=T;
            }
            else{
                ans+=(T-diff);
            }
        }
    }
    cout << ans;
}
