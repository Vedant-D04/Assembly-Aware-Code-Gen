#include <cstdio>
#include <vector>
#include <algorithm>

const int N = 1000000;
std::vector<int> prime;
bool isNotPrime[N] = {true, true};

void sieve() {
    for (int i = 2; i < N; ++i) {
        if (!isNotPrime[i]) {
            prime.push_back(i);
            for (long long j = (long long)i * i; j < N; j += i) {
                isNotPrime[j] = true;
            }
        }
    }
}

int main() {
    sieve();
    int n;
    while (scanf("%d", &n) == 1 && n > 0) {
        int cnt = 0;
        int left = 0, right = prime.size() - 1;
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
