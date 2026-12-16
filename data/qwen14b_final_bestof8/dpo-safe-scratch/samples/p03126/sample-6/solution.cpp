#include <bits/stdc++.h>
using namespace std;

int main(){
    int n,m;
    cin>>n>>m;
    vector<int> v(m+1,0);
    for(int i=0;i<n;i++){
        int k;
        cin>>k;
        vector<int> temp(k,0);
        for(int j=0;j<k;j++) cin>>temp[j];
        sort(temp.begin(),temp.end());
        for(int j=0;j<temp.size()-1;j++){
            if(temp[j]==temp[j+1]) temp.erase(temp.begin()+j);
        }
        for(int j=0;j<temp.size();j++){
            v[temp[j]]++;
        }
    }
    int ans=0;
    for(int i=1;i<=m;i++){
        if(v[i]==n) ans++;
    }
    cout<<ans;
}
