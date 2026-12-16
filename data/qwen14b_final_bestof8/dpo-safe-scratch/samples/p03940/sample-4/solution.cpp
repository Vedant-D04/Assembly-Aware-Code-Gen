#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    long long n,e,t;
    cin>>n>>e>>t;
    vector<long long> bears(n);
    for(auto &x:bears) cin>>x;
    long long ans=0;
    for(long long i=0;i<n;i++){
        ans+=max((long long)0,bears[i]-i*t);
    }
    ans+=e-bears.back();
    cout<<ans;
}
