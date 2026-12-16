#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    ll M;
    cin >> N >> M;
    vector<ll> A(N);
    for(int i=0;i<N;++i){
        cin >> A[i];
    }
    vector<ll> prefix_sum(N+1,0);
    for(int i=0;i<N;++i){
        prefix_sum[i+1] = (prefix_sum[i] + A[i]) % M;
    }
    map<ll,ll> count;
    ll ans = 0;
    for(int i=0;i<=N;++i){
        if(count.find(prefix_sum[i]) != count.end()){
            ans += count[prefix_sum[i]];
        }
        count[prefix_sum[i]]++;
    }
    cout << ans << '\n';
}
