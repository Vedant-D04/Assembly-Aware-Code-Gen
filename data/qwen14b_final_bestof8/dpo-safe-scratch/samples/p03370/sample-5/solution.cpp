#include <bits/stdc++.h>
using namespace std;

int main(){
    int n,x;
    cin>>n>>x;
    vector<int> v(n);
    for(auto &i:v) cin>>i;
    long long sum=accumulate(v.begin(),v.end(),0LL);
    if(sum>x){
        cout<<n;
        return 0;
    }
    x-=sum;
    sort(v.begin(),v.end());
    int ans=n;
    for(int i=0;i<n;i++){
        ans+=(x/v[i]);
        x%=v[i];
    }
    cout<<ans;
}
