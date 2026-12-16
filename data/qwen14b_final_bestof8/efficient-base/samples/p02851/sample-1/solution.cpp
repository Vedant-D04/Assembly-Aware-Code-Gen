#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    ll K;
    cin >> N >> K;
    
    vector<ll> A(N);
    for(int i = 0; i < N; ++i){
        cin >> A[i];
    }
    
    ll sum = 0;
    ll ans = 0;
    unordered_map<ll, ll> prefix_count;
    prefix_count[0] = 1;
    
    for(int i = 0; i < N; ++i){
        sum += A[i];
        ll current_remainder = sum % K;
        ll target_remainder = current_remainder - (i + 1);
        if(target_remainder < 0) target_remainder += K;
        
        if(prefix_count.count(target_remainder)){
            ans += prefix_count[target_remainder];
        }
        
        prefix_count[current_remainder]++;
    }
    
    cout << ans << '\n';
    return 0;
}
