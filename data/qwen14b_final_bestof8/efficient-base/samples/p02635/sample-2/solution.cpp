#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MOD = 998244353;

ll power(ll x, ll y) {
    ll res = 1;
    x = x % MOD;
    while (y > 0) {
        if (y & 1)
            res = (res * x) % MOD;
        y = y >> 1;
        x = (x * x) % MOD;
    }
    return res;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    string S;
    ll K;
    cin >> S >> K;
    
    int n = S.size();
    int zero_count = 0;
    int one_count = 0;
    
    for(char c : S){
        if(c == '0') zero_count++;
        else one_count++;
    }
    
    // If there are no 0s or no 1s, only one possible string
    if(zero_count == 0 || one_count == 0){
        cout << 1 << "\n";
        return 0;
    }
    
    // Calculate the number of ways to arrange the string
    // This is equivalent to choosing positions for zeros in a sequence of ones
    // We need to choose zero_count positions out of (zero_count + one_count - 1)
    // This is a combinatorial problem: C(n-1, k-1)
    // Where n = zero_count + one_count and k = zero_count
    
    ll total_ways = 1;
    for(int i = 0; i < zero_count; ++i){
        total_ways = (total_ways * (zero_count + one_count - 1 - i)) % MOD;
        total_ways = (total_ways * power(i + 1, MOD - 2)) % MOD;
    }
    
    // Now we need to consider the operations
    // Each operation can be seen as choosing a 0 and a 1 and swapping them
    // The number of ways to choose a 0 and a 1 is zero_count * one_count
    // We need to raise this to the power of K
    
    ll operations_ways = power(zero_count * one_count % MOD, K);
    
    // The final answer is the product of the two results
    ll result = (total_ways * operations_ways) % MOD;
    
    cout << result << "\n";
    return 0;
}
