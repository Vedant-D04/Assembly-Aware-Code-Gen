#include <iostream>
#include <vector>
using namespace std;

// Function to check if a number is prime
bool is_prime(int num) {
    if (num <= 1) return false;
    if (num <= 3) return true;
    if (num % 2 == 0 || num % 3 == 0) return false;
    for (int i = 5; i * i <= num; i += 6) {
        if (num % i == 0 || num % (i + 2) == 0) return false;
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    while (cin >> N) {
        vector<int> primes;
        for (int i = 1; i <= N; ++i) {
            if (is_prime(i)) {
                primes.push_back(i);
            }
        }

        int count = 0;
        int n = primes.size();
        for (int i = 0; i < n / 2; ++i) {
            if (primes[i] + primes[n - 1 - i] == N + 1) {
                ++count;
            }
        }

        cout << count << '\n';
    }

    return 0;
}
