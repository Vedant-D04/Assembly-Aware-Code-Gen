#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    long long n,e,t;
    cin>>n>>e>>t;
    vector<long long> v(n);
    for(auto &x:v)cin>>x;
    long long ans=0;
    for(int i=0;i<n;i++){
        ans+=max((long long)0,t-(v[i]-ans));
    }
    ans+=e-v.back();
    cout<<ans;
}
