#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

const int MAXN = 10000;
bool is_prime[MAXN + 1];

void sieve_of_eratosthenes() {
    fill(is_prime, is_prime + MAXN + 1, true);
    is_prime[0] = is_prime[1] = false;
    for (int i = 2; i <= sqrt(MAXN); ++i) {
        if (is_prime[i]) {
            for (int j = i * i; j <= MAXN; j += i) {
                is_prime[j] = false;
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    sieve_of_eratosthenes();

    int N;
    while (cin >> N) {
        int count = 0;
        for (int i = 1; i <= (N + 1) / 2; ++i) {
            if (is_prime[i] && is_prime[N - i + 1]) {
                ++count;
            }
        }
        cout << count << '\n';
    }

    return 0;
}
