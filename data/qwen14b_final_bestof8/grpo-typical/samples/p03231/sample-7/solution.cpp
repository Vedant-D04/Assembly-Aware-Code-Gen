#include <iostream>
#include <string>
#include <numeric>

using namespace std;

int main() {
    long long n, m;
    string s, t;
    cin >> n >> m >> s >> t;

    // Calculate the least common multiple (LCM) of n and m
    long long lcm = (n * m) / __gcd(n, m);

    // Check if a good string can be formed
    bool is_good = true;
    for (long long i = 0; i < __gcd(n, m); ++i) {
        if (s[i * lcm / m] != t[i * lcm / n]) {
            is_good = false;
            break;
        }
    }

    // Output the result
    if (is_good) {
        cout << lcm << '\n';
    } else {
        cout << -1 << '\n';
    }

    return 0;
}
