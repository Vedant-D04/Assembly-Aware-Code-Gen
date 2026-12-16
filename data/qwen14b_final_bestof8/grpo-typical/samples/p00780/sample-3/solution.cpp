#include <cstdio>
#include <vector>

const int N = 1000000;
std::vector<bool> isNotPrime(N, true);
std::vector<int> primes;

void sieve() {
    isNotPrime[0] = isNotPrime[1] = false;
    for (int i = 2; i < N; ++i) {
        if (!isNotPrime[i]) {
            primes.push_back(i);
            for (long long j = (long long)i * i; j < N; j += i) {
                isNotPrime[j] = true;
            }
        }
    }
}

int countPairs(int n) {
    int cnt = 0;
    for (int i = 0, j = primes.size() - 1; i <= j; ) {
        int sum = primes[i] + primes[j];
        if (sum == n) {
            ++cnt;
            ++i;
            --j;
        } else if (sum < n) {
            ++i;
        } else {
            --j;
        }
    }
    return cnt;
}

int main() {
    sieve();
    int n;
    while (scanf("%d", &n) == 1 && n != 0) {
        printf("%d\n", countPairs(n));
    }
    return 0;
}
