#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N;
    cin >> N;
    vector<int> a(N);
    for(int &x : a) cin >> x;
    
    // Calculate prefix sums
    vector<int> ps(N+1);
    for(int i = 0; i < N; ++i){
        ps[i+1] = (ps[i] + a[i]) % MOD;
    }
    
    // Count occurrences of each sum
    map<int, int> cnt;
    for(int i = 0; i <= N; ++i){
        cnt[ps[i]]++;
    }
    
    long long ans = 0;
    for(auto &[R, cR] : cnt){
        for(auto &[G, cG] : cnt){
            if(G > R) continue;
            int B = (ps[N] - R - G + MOD) % MOD;
            if(B > G) continue;
            if(R + G > B && R + B > G && G + B > R){
                ans += (long long)cR * cG * cnt[B];
                ans %= MOD;
            }
        }
    }
    
    cout << ans << '\n';
}
