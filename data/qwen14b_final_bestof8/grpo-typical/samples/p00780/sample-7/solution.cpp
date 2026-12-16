#include <cstdio>
#include <vector>
#include <cmath>

const int MAX = 1000000;
bool isPrime[MAX + 1];
std::vector<int> primes;

void sieve() {
    std::fill(isPrime, isPrime + MAX + 1, true);
    isPrime[0] = isPrime[1] = false;
    for (int i = 2; i <= std::sqrt(MAX); ++i) {
        if (isPrime[i]) {
            for (int j = i * i; j <= MAX; j += i) {
                isPrime[j] = false;
            }
        }
    }
    for (int i = 2; i <= MAX; ++i) {
        if (isPrime[i]) {
            primes.push_back(i);
        }
    }
}

int main() {
    sieve();
    
    int n;
    while (~scanf("%d", &n) && n > 0) {
        int cnt = 0;
        int left = 0;
        int right = primes.size() - 1;
        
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
