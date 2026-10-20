#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;

int main(){
    long long N, A, B, K;
    cin >> N >> A >> B >> K;
    
    // If K is 0, the only way is to leave all layers uncolored
    if(K == 0){
        cout << 1 << endl;
        return 0;
    }
    
    // If A > B, swap A and B to simplify the problem
    if(A > B) swap(A, B);
    
    // Calculate the maximum number of green layers we can have
    long long maxGreen = K / (A + B);
    if(maxGreen > N) maxGreen = N;
    
    long long ans = 0;
    for(long long g = 0; g <= maxGreen; ++g){
        long long remaining = K - g * (A + B);
        if(remaining < 0) break;
        
        // Calculate the number of ways to distribute the remaining score among red and blue layers
        long long r = remaining / A;
        long long b = remaining % A;
        
        if(r + g + b <= N){
            // Calculate the number of ways to choose positions for red, green, and blue layers
            long long ways = 1;
            ways = ways * (N - g) % MOD;
            ways = ways * nCr(N - g, r) % MOD;
            ans = (ans + ways) % MOD;
        }
    }
    
    cout << ans << endl;
    return 0;
}
