#include <cstdio>
#include <algorithm>

const int N = 1000000;
bool isNotPrime[N] = {true, true};
int prime[N];
int num_prime = 0;

void sieve() {
    for (int i = 2; i < N; ++i) {
        if (!isNotPrime[i]) {
            prime[num_prime++] = i;
            for (int j = i * 2; j < N; j += i) {
                isNotPrime[j] = true;
            }
        }
    }
}

int countPairs(int n) {
    int left = 0, right = num_prime - 1;
    int count = 0;
    while (left <= right) {
        int sum = prime[left] + prime[right];
        if (sum == n) {
            ++count;
            ++left;
            --right;
        } else if (sum < n) {
            ++left;
        } else {
            --right;
        }
    }
    return count;
}

int main() {
    sieve();
    int n;
    while (scanf("%d", &n) && n) {
        printf("%d\n", countPairs(n));
    }
    return 0;
}
