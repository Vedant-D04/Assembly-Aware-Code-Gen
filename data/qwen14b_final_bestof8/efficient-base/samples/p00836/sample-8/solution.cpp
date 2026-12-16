#include <bits/stdc++.h>
using namespace std;

bool is_prime(int n) {
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    for (int i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) return false;
    }
    return true;
}

void generate_primes(int limit, vector<int>& primes) {
    for (int i = 2; i <= limit; ++i) {
        if (is_prime(i)) {
            primes.push_back(i);
        }
    }
}

int count_representations(int n, const vector<int>& primes) {
    int count = 0;
    int left = 0, right = 0;
    int sum = 0;
    while (right < primes.size()) {
        sum += primes[right];
        while (sum > n) {
            sum -= primes[left];
            ++left;
        }
        if (sum == n) {
            ++count;
        }
        ++right;
    }
    return count;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int MAX_LIMIT = 10000;
    vector<int> primes;
    generate_primes(MAX_LIMIT, primes);

    int n;
    while (cin >> n && n != 0) {
        cout << count_representations(n, primes) << '\n';
    }

    return 0;
}
