#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    long long a, b;
    cin >> a >> b;
    
    // Compute gcd
    long long g = __gcd(a, b);
    
    // Prime factorize gcd
    map<long long, int> prime_factors;
    for(long long i = 2; i * i <= g; ++i){
        while(g % i == 0){
            prime_factors[i]++;
            g /= i;
        }
    }
    if(g > 1) prime_factors[g]++;
    
    // The answer is the number of distinct prime factors
    cout << prime_factors.size() << '\n';
}
