#include <iostream>
using namespace std;

int main() {
    long long N, M;
    cin >> N >> M;

    // The maximum possible GCD is the largest number that can divide both N and M
    // This is essentially the greatest common divisor of M and N
    long long gcd = 0;
    for (long long i = 1; i * i <= M; ++i) {
        if (M % i == 0) {
            if (i <= N) {
                gcd = max(gcd, i);
            }
            if (M / i <= N) {
                gcd = max(gcd, M / i);
            }
        }
    }

    cout << gcd << endl;
    return 0;
}
