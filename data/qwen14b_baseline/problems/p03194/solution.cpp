#include <iostream>
#include <cmath>

using namespace std;

long long gcd(long long a, long long b) {
    while (b != 0) {
        long long temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

int main() {
    long long N, P;
    cin >> N >> P;

    if (P == 1) {
        cout << 1 << endl;
        return 0;
    }

    long long max_gcd = 1;
    for (long long i = 2; i <= sqrt(P); ++i) {
        if (P % i == 0) {
            long long count = 0;
            long long temp = P;
            while (temp % i == 0) {
                temp /= i;
                ++count;
            }
            if (count >= N) {
                max_gcd = max(max_gcd, i);
            }
        }
    }

    if (P > 1 && N == 1) {
        max_gcd = max(max_gcd, P);
    }

    cout << max_gcd << endl;
    return 0;
}
