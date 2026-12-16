#include <cstdio>
#include <cmath>
#include <vector>

const int MAXN = 1000000;
std::vector<int> prime;
bool isNotPrime[MAXN];

int main() {
    // Sieve of Eratosthenes to find all primes up to MAXN
    for (long long i = 2; i < MAXN; ++i) {
        if (!isNotPrime[i]) {
            prime.push_back(i);
            for (long long j = i * i; j < MAXN; j += i) {
                isNotPrime[j] = true;
            }
        }
    }

    int n;
    while (scanf("%d", &n) != EOF && n) {
        int cnt = 0;
        int j = 0;
        for (int i = 0; prime[i] <= n / 2; ++i) {
            while (j < prime.size() && prime[j] < n - prime[i]) {
                ++j;
            }
            if (j >= prime.size() || prime[j] > n - prime[i]) {
                --j;
            }
            if (prime[i] + prime[j] == n) {
                ++cnt;
            }
        }
        printf("%d\n", cnt);
    }
    return 0;
}
