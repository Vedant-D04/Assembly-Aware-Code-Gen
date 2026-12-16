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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    vector<int> primes;
    for (int i = 2; i <= 10000; ++i) {
        if (is_prime(i)) primes.push_back(i);
    }
    
    int n;
    while (cin >> n && n != 0) {
        int count = 0;
        for (int start = 0; start < primes.size(); ++start) {
            int sum = 0;
            for (int end = start; end < primes.size(); ++end) {
                sum += primes[end];
                if (sum == n) {
                    ++count;
                    break;
                } else if (sum > n) {
                    break;
                }
            }
        }
        cout << count << '\n';
    }
    
    return 0;
}
