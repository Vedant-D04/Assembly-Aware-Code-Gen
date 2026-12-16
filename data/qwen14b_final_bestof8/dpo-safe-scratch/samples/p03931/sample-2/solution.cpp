#include <iostream>
#include <vector>
#include <numeric>
using namespace std;

const int MOD = 1e9 + 7;

int main(){
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for(auto &x: a) cin >> x;
    
    // Calculate the total number of subsets of 'a'
    long long total_subsets = 1LL << n;
    
    // If 'k' is zero, then any subset is valid, so just return the total number of subsets
    if(k == 0){
        cout << (total_subsets - 1) % MOD << "\n";
        return 0;
    }
    
    // Precompute the factorial values up to n
    vector<long long> fact(n+1, 1);
    for(int i=2; i<=n; i++) fact[i] = (fact[i-1] * i) % MOD;
    
    // Precompute the modular inverses
    vector<long long> inv_fact(n+1, 1);
    inv_fact[n] = pow(fact[n], MOD - 2, MOD);
    for(int i=n-1; i>=1; i--) inv_fact[i] = (inv_fact[i+1] * (i+1)) % MOD;
    
    long long ans = 0;
    
    // Iterate over all possible subset sizes
    for(int r=1; r<=n; r++){
        // Count the number of subsets of size 'r' with XOR sum 'k'
        long long count = 0;
        for(int mask=0; mask<(1<<n); mask++){
            if(__builtin_popcount(mask) == r){
                int xor_sum = 0;
                for(int j=0; j<n; j++){
                    if(mask & (1<<j)){
                        xor_sum ^= a[j];
                    }
                }
                if(xor_sum == k){
                    count++;
                }
            }
        }
        
        // Add the contribution of these subsets to the answer
        ans = (ans + (count * fact[r]) % MOD * inv_fact[n-r] % MOD) % MOD;
    }
    
    cout << ans << "\n";
    return 0;
}
