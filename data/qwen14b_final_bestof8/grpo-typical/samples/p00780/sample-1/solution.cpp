#include <cstdio>
#include <vector>

constexpr int N = 1000000;
std::vector<int> prime;

void sieve_of_eratosthenes() {
    bool isNotPrime[N] = {true, true};
    for (long i = 2; i < N; ++i) {
        if (!isNotPrime[i]) {
            prime.push_back(i);
        }
        for (size_t j = 0; j < prime.size() && i * prime[j] < N; ++j) {
            isNotPrime[i * prime[j]] = true;
            if (i % prime[j] == 0) {
                break;
            }
        }
    }
}

int main() {
    sieve_of_eratosthenes();

    int n;
    while (scanf("%d", &n) == 1 && n != 0) {
        int cnt = 0;
        size_t i = 0;
        while (i < prime.size() && prime[i] <= n / 2) {
            size_t j = i;
            while (j < prime.size() && prime[i] + prime[j] <= n) {
                if (prime[i] + prime[j] == n) {
                    ++cnt;
                }
                ++j;
            }
            ++i;
        }
        printf("%d\n", cnt);
    }
    return 0;
}
