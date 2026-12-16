#include <bits/stdc++.h>
using namespace std;

const int PrimeMax = 100001;
bool is_prime[PrimeMax];

void Eratosthenes(int N) {
    memset(is_prime, 1, sizeof(is_prime));
    is_prime[0] = is_prime[1] = 0;
    for(int i = 2; i * i <= N; ++i) {
        if(is_prime[i]) {
            for(int j = i * i; j <= N; j += i) {
                is_prime[j] = 0;
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    Eratosthenes(PrimeMax);
    
    int N;
    while(cin >> N) {
        int ans = 0;
        for(int i = 1; i <= N / 2; ++i) {
            if(is_prime[i] && is_prime[N - i + 1]) {
                ++ans;
            }
        }
        cout << ans << '\n';
    }
    return 0;
}
