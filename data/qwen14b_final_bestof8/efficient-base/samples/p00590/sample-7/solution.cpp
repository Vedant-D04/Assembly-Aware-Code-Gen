#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

bool is_prime(int num) {
    if (num <= 1) return false;
    if (num == 2) return true;
    if (num % 2 == 0) return false;
    for (int i = 3; i <= sqrt(num); i += 2) {
        if (num % i == 0) return false;
    }
    return true;
}

int count_prime_pairs(int N) {
    int count = 0;
    for (int i = 1; i <= (N + 1) / 2; ++i) {
        if (is_prime(i) && is_prime(N - i + 1)) {
            ++count;
        }
    }
    return count;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    while (cin >> N) {
        cout << count_prime_pairs(N) << '\n';
    }

    return 0;
}
