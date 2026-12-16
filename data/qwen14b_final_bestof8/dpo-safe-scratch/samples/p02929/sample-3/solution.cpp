#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MOD = 1e9 + 7;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N;
    cin >> N;
    string S;
    cin >> S;
    
    // Count the number of black squares
    int black_count = 0;
    for(char c : S){
        if(c == 'B') black_count++;
    }
    
    // If the number of black squares is not even, it's impossible to make all squares white
    if(black_count % 2 != 0){
        cout << 0 << "\n";
        return 0;
    }
    
    // Calculate the number of ways to partition the string into N ranges
    // Each range must contain an even number of black squares
    // This is equivalent to finding the number of valid ways to pair up the black squares
    
    // The number of ways to pair up k items is given by (k-1)!!
    // For even k, this is (k/2)!
    
    ll result = 1;
    ll k = black_count / 2;
    for(int i = 1; i <= k; ++i){
        result = (result * i) % MOD;
    }
    
    // Now we need to consider the positions of the white squares
    // We need to ensure that the ranges do not overlap and cover all squares
    // This can be done by considering the gaps between black squares
    
    // The number of gaps between black squares is black_count - 1
    // We need to choose N-1 gaps out of these to form the ranges
    // This is given by C(black_count - 1, N - 1)
    
    // Calculate C(black_count - 1, N - 1) % MOD
    vector<ll> fact(black_count + 1, 1);
    for(int i = 2; i <= black_count; ++i){
        fact[i] = (fact[i - 1] * i) % MOD;
    }
    
    ll inv_fact[black_count + 1];
    inv_fact[black_count] = modInverse(fact[black_count], MOD);
    for(int i = black_count - 1; i >= 0; --i){
        inv_fact[i] = (inv_fact[i + 1] * (i + 1)) % MOD;
    }
    
    ll comb = (fact[black_count - 1] * inv_fact[N - 1]) % MOD;
    comb = (comb * inv_fact[black_count - N]) % MOD;
    
    result = (result * comb) % MOD;
    
    cout << result << "\n";
    return 0;
}

// Function to calculate modular inverse using Fermat's little theorem
ll modInverse(ll a, ll m){
    return power(a, m - 2, m);
}

// Function to calculate (base^exp) % mod using binary exponentiation
ll power(ll base, ll exp, ll mod){
    ll result = 1;
    base %= mod;
    while(exp > 0){
        if(exp & 1){
            result = (result * base) % mod;
        }
        base = (base * base) % mod;
        exp >>= 1;
    }
    return result;
}
