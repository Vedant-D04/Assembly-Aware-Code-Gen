#include<bits/stdc++.h>
using namespace std;

const int kN = 11000;

vector<int> primes;
vector<int> prime_sum;

void sieve() {
    bool is_prime[kN + 1];
    memset(is_prime, true, sizeof(is_prime));
    is_prime[0] = is_prime[1] = false;

    for(int i = 2; i <= kN; i++) {
        if(is_prime[i]) {
            primes.push_back(i);
            for(int j = i * i; j <= kN; j += i) {
                is_prime[j] = false;
            }
        }
    }

    prime_sum.resize(primes.size() + 1);
    for(int i = 0; i < primes.size(); i++) {
        prime_sum[i + 1] = prime_sum[i] + primes[i];
    }
}

int main(){
    sieve();

    int n;
    while(cin >> n, n) {
        int ans = 0;
        for(int i = 0; i < primes.size(); i++) {
            if(primes[i] > n) break;
            int left = i, right = primes.size();
            while(right - left > 1) {
                int mid = (left + right) / 2;
                if(prime_sum[mid] - prime_sum[i] <= n) {
                    left = mid;
                } else {
                    right = mid;
                }
            }
            if(prime_sum[left] - prime_sum[i] == n) {
                ans++;
            }
        }
        cout << ans << '\n';
    }
}
