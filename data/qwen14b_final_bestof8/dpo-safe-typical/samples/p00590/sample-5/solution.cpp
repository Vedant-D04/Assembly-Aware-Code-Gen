#include <bits/stdc++.h>
using namespace std;

#define rep(i,n) for(int i=0;i<(n);++i)

const int PrimeMax = 10001;
bool is_prime[PrimeMax];

void sieve_of_eratosthenes(int N) {
    memset(is_prime, true, sizeof(is_prime));
    is_prime[0] = is_prime[1] = false;
    for(int p = 2; p*p <= N; ++p) {
        if(is_prime[p]) {
            for(int multiple = p*p; multiple <= N; multiple += p) {
                is_prime[multiple] = false;
            }
        }
    }
}

int main(){
    cin.tie(0);
    ios::sync_with_stdio(false);
    sieve_of_eratosthenes(PrimeMax);
    int N;
    while(cin >> N){
        int pairs = 0;
        for(int i = 1; i <= N/2; ++i){
            if(is_prime[i] && is_prime[N-i+1]){
                ++pairs;
            }
        }
        cout << pairs << '\n';
    }
    return 0;
}
