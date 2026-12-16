#include <cstdio>
#include <vector>

const int N = 1000000;
std::vector<int> prime;
bool isNotPrime[N] = {true, true};

void sieve() {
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
    int n;
    sieve();
    while (scanf("%d", &n) == 1 && n > 0) {
        int cnt = 0;
        int left = 0;
        int right = prime.size() - 1;
        while (left <= right) {
            int sum = prime[left] + prime[right];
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
