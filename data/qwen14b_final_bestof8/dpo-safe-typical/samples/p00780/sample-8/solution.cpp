#include <cstdio>
#include <vector>

const int N = 1000000;
std::vector<int> prime;
std::vector<bool> isNotPrime(N, false);

void sieve() {
    prime.push_back(2);
    for (long long i = 3; i < N; i += 2) {
        if (!isNotPrime[i]) {
            prime.push_back(i);
            if (i * i < N) {
                for (long long j = i * i; j < N; j += i) {
                    isNotPrime[j] = true;
                }
            }
        }
    }
}

int main() {
    int n;
    sieve();
    
    while (~scanf("%d", &n) && n > 0) {
        int cnt = 0;
        int left = 0, right = prime.size() - 1;
        
        while (left <= right) {
            int sum = prime[left] + prime[right];
            if (sum == n) {
                cnt++;
                left++;
                right--;
            } else if (sum < n) {
                left++;
            } else {
                right--;
            }
        }
        
        printf("%d\n", cnt);
    }
    
    return 0;
}
