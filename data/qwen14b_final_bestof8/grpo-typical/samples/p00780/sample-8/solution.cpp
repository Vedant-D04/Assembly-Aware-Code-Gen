#include <cstdio>
#include <vector>
#include <unordered_set>

const int N = 1000000;
std::vector<int> primes;
std::unordered_set<int> is_prime;

void sieve() {
    std::vector<bool> not_prime(N, false);
    for (long i = 2; i < N; ++i) {
        if (!not_prime[i]) {
            primes.push_back(i);
            is_prime.insert(i);
            for (long j = i * i; j < N; j += i) {
                not_prime[j] = true;
            }
        }
    }
}

int count_goldbach_pairs(int n) {
    int count = 0;
    for (int i = 0; primes[i] <= n / 2; ++i) {
        int complement = n - primes[i];
        if (is_prime.count(complement)) {
            count++;
        }
    }
    return count;
}

int main() {
    sieve();
    int n;
    while (scanf("%d", &n) && n > 0) {
        printf("%d\n", count_goldbach_pairs(n));
    }
    return 0;
}
