#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N;
    ll M;
    cin >> N >> M;
    
    vector<ll> A(N);
    for(int i=0;i<N;i++) cin >> A[i];
    
    vector<ll> prefix(N+1, 0);
    for(int i=0;i<N;i++){
        prefix[i+1] = (prefix[i] + A[i]) % M;
    }
    
    map<ll, int> count;
    count[0] = 1;
    
    ll ans = 0;
    for(int i=1;i<=N;i++){
        ll curr = prefix[i];
        if(count.find(curr) != count.end()){
            ans += count[curr];
        }
        count[curr]++;
    }
    
    cout << ans << "\n";
    
}
