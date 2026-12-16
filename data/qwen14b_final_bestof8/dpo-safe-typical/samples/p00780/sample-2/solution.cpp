#include <cstdio>
#include <vector>

const int N = 1000000;
std::vector<int> primes;
bool isNotPrime[N] = {true, true};

void sieve() {
    for (long long i = 2; i < N; ++i) {
        if (!isNotPrime[i]) {
            primes.push_back(i);
        }
        for (size_t j = 0; j < primes.size() && i * primes[j] < N; ++j) {
            isNotPrime[i * primes[j]] = true;
            if (i % primes[j] == 0) break;
        }
    }
}

int main() {
    sieve();
    int n;
    while (scanf("%d", &n) == 1 && n > 0) {
        int cnt = 0;
        size_t left = 0, right = primes.size() - 1;
        while (left <= right) {
            int sum = primes[left] + primes[right];
            if (sum == n) {
                ++cnt;
                ++left;
                --right;
            } else if (sum < n) {
                ++left;
            } else {
                --right;
            }
        }
        printf("%d\n", cnt);
    }
    return 0;
}
