#include<bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);cin.tie(0);
    int n;
    cin>>n;
    vector<int>A(n),B(n),C(n);
    for(int &x:A) cin>>x;
    for(int &x:B) cin>>x;
    for(int &x:C) cin>>x;
    sort(A.begin(),A.end());
    sort(B.begin(),B.end());
    sort(C.begin(),C.end());
    long long ans=0;
    for(int i=0;i<n;i++){
        auto it1=lower_bound(A.begin(),A.end(),B[i]);
        int cnt1=it1-A.begin();
        auto it2=upper_bound(C.begin(),C.end(),B[i]);
        int cnt2=C.end()-it2;
        ans+=(long long)cnt1*cnt2;
    }
    cout<<ans;
}
