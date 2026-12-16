#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    ll L, N;
    cin >> L >> N;
    
    vector<ll> X(N);
    for(int i = 0;i < N;i++)
        cin >> X[i];
        
    sort(X.begin(),X.end());
    
    ll maxDist = 0;
    
    // Try going counter-clockwise first
    ll prevPos = 0;
    for(int i = 0;i < N;i++){
        ll curDist = X[i] - prevPos;
        maxDist = max(maxDist,curDist);
        prevPos = X[i];
    }
    maxDist = max(maxDist,L - prevPos);
    
    // Now try going clockwise
    prevPos = L;
    for(int i = N-1;i >= 0;i--){
        ll curDist = prevPos - X[i];
        maxDist = max(maxDist,curDist);
        prevPos = X[i];
    }
    maxDist = max(maxDist,X[0]);
    
    cout << maxDist;
}
