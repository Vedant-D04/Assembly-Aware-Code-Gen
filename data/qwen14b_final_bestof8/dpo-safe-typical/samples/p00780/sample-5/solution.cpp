#include <cstdio>
#include <vector>

const int MAXN = 1000000;
std::vector<int> primes;

void sieveOfEratosthenes() {
    bool isPrime[MAXN + 1];
    for (int i = 2; i <= MAXN; ++i) {
        isPrime[i] = true;
    }
    for (int p = 2; p * p <= MAXN; ++p) {
        if (isPrime[p]) {
            for (int i = p * p; i <= MAXN; i += p) {
                isPrime[i] = false;
            }
        }
    }
    for (int p = 2; p <= MAXN; ++p) {
        if (isPrime[p]) {
            primes.push_back(p);
        }
    }
}

int countPairs(int n) {
    int cnt = 0;
    int left = 0, right = primes.size() - 1;
    while (left <= right) {
        if (primes[left] + primes[right] == n) {
            ++cnt;
            ++left;
            --right;
        } else if (primes[left] + primes[right] < n) {
            ++left;
        } else {
            --right;
        }
    }
    return cnt;
}

int main() {
    sieveOfEratosthenes();
    int n;
    while (scanf("%d", &n) == 1 && n != 0) {
        printf("%d\n", countPairs(n));
    }
    return 0;
}
