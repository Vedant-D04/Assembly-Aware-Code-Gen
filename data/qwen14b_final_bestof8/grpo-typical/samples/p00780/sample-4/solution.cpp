#include <cstdio>
#include <bitset>

const int N = 1000000;
int prime[N] = {0};
int num_prime = 0;
std::bitset<N> isNotPrime;

void sieve() {
    for (int i = 2; i < N; ++i) {
        if (!isNotPrime[i]) {
            prime[num_prime++] = i;
            for (long long j = (long long)i * i; j < N; j += i) {
                isNotPrime[j] = true;
            }
        }
    }
}

int main() {
    sieve();
    
    int n;
    while (~scanf("%d", &n) && n != 0) {
        int cnt = 0;
        for (int i = 0; i < num_prime && prime[i] <= n / 2; ++i) {
            int complement = n - prime[i];
            if (complement >= prime[i] && !isNotPrime[complement]) {
                cnt++;
            }
        }
        printf("%d\n", cnt);
    }
    
    return 0;
}
