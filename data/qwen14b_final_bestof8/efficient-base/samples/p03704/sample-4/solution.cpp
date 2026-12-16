#include <iostream>
using namespace std;

long long rev(long long n) {
    long long res = 0;
    while (n > 0) {
        res = res * 10 + n % 10;
        n /= 10;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long D;
    cin >> D;

    long long count = 0;
    long long limit = 1000000000LL - D;

    for (long long N = 1; N <= limit; ++N) {
        if (rev(N) == N + D) {
            ++count;
        }
    }

    cout << count << '\n';

    return 0;
}
