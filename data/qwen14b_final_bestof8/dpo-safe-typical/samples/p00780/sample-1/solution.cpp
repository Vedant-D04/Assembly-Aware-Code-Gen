#include <cstdio>
#include <vector>
using namespace std;

const int MAXN = 1000000;
vector<int> primes;

void sieve() {
    vector<bool> isPrime(MAXN, true);
    isPrime[0] = isPrime[1] = false;
    for (int i = 2; i < MAXN; ++i) {
        if (isPrime[i]) {
            primes.push_back(i);
            for (long long j = 1LL * i * i; j < MAXN; j += i) {
                isPrime[j] = false;
            }
        }
    }
}

int main() {
    sieve();
    
    int n;
    while (scanf("%d", &n) && n > 0) {
        int cnt = 0;
        int left = 0, right = primes.size() - 1;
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
