#include <bits/stdc++.h>
using namespace std;

int main(){
    long long N,M;
    while(cin>>N>>M){
        if(N==0 && M==0) break;
        int ans=0;
        for(long long i=N;i<=M;i*=N){
            ans+=M/i;
        }
        cout<<ans<<endl;
    }
}
