#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

const int MAX_N = 10000;
vector<bool> is_prime(MAX_N + 1, true);

void sieve_of_eratosthenes() {
    is_prime[0] = is_prime[1] = false;
    for (int i = 2; i <= MAX_N; ++i) {
        if (is_prime[i]) {
            for (int j = i * i; j <= MAX_N; j += i) {
                is_prime[j] = false;
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    sieve_of_eratosthenes();

    int n;
    while (cin >> n) {
        int count = 0;
        for (int i = 1; i <= (n + 1) / 2; ++i) {
            if (is_prime[i] && is_prime[n - i + 1]) {
                ++count;
            }
        }
        cout << count << '\n';
    }

    return 0;
}
