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
    for(auto &x: A) cin >> x;
    
    // Calculate prefix sums
    vector<ll> prefix_sum(N+1, 0);
    for(int i=0; i<N; ++i){
        prefix_sum[i+1] = (prefix_sum[i] + A[i]) % M;
    }
    
    // Count occurrences of each prefix sum modulo M
    map<ll, int> count;
    for(int i=0; i<=N; ++i){
        count[prefix_sum[i]]++;
    }
    
    // Calculate the number of valid pairs (l, r)
    ll result = 0;
    for(const auto &p: count){
        ll v = p.second;
        result += (v * (v - 1)) / 2;
    }
    
    cout << result;
}
