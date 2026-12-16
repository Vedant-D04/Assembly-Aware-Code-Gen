#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    ll N, M;
    cin >> N >> M;
    
    vector<ll> A(N);
    for(auto &x : A) cin >> x;
    
    vector<ll> prefix_sum(N+1, 0);
    for(ll i = 0; i < N; ++i){
        prefix_sum[i+1] = (prefix_sum[i] + A[i]) % M;
    }
    
    map<ll, ll> remainder_count;
    remainder_count[0] = 1;
    ll result = 0;
    
    for(ll i = 1; i <= N; ++i){
        auto it = remainder_count.find(prefix_sum[i]);
        if(it != remainder_count.end()){
            result += it->second;
        }
        ++remainder_count[prefix_sum[i]];
    }
    
    cout << result << "\n";
    
    return 0;
}
