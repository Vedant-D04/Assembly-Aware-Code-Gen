#include <bits/stdc++.h>
#define range(i, a, b) for(int i = (a); i < (b); i++)
#define rep(i, b) range(i, 0, b)
#define all(a) (a).begin(), (a).end()
#define debug(x) cout << "debug " << x << '\n';
#define INF (1 << 30)
using namespace std;

const int kN = 11000;

bool isPrime[kN];
vector<int> primes;

void generatePrimes() {
    memset(isPrime, true, sizeof(isPrime));
    isPrime[0] = isPrime[1] = false;
    for (int i = 2; i * i < kN; i++) {
        if (isPrime[i]) {
            for (int j = i * i; j < kN; j += i) {
                isPrime[j] = false;
            }
        }
    }
    for (int i = 2; i < kN; i++) {
        if (isPrime[i]) {
            primes.push_back(i);
        }
    }
}

int main() {
    generatePrimes();

    int n;
    while (cin >> n, n) {
        int ans = 0;
        int left = 0, right = 0, sum = 0;
        while (left < primes.size()) {
            if (sum < n) {
                sum += primes[right++];
            } else if (sum > n) {
                sum -= primes[left++];
            } else {
                ans++;
                sum -= primes[left++];
            }
        }
        cout << ans << '\n';
    }
}
