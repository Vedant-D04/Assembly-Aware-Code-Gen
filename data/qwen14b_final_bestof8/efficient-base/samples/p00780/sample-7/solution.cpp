#include <iostream>
#include <vector>
using namespace std;

const int MAXN = 65536;
bool is_prime[MAXN];
vector<int> primes;

void sieve() {
    fill(is_prime, is_prime + MAXN, true);
    is_prime[0] = is_prime[1] = false;
    for (int i = 2; i * i < MAXN; ++i) {
        if (is_prime[i]) {
            for (int j = i * i; j < MAXN; j += i) {
                is_prime[j] = false;
            }
        }
    }
    for (int i = 2; i < MAXN; ++i) {
        if (is_prime[i]) {
            primes.push_back(i);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    sieve();

    int n;
    while (cin >> n && n != 0) {
        int count = 0;
        int left = 0, right = primes.size() - 1;
        while (left <= right) {
            int sum = primes[left] + primes[right];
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
        cout << count << '\n';
    }

    return 0;
}
