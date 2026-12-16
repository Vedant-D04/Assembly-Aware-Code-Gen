#include <iostream>
#include <cmath>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long N;
    cin >> N;

    int count = 0;
    long long limit = static_cast<long long>(sqrt(N)) + 1;

    for (long long p = 2; p <= limit; ++p) {
        if (N % p == 0) {
            ++count;
            while (N % p == 0) {
                N /= p;
            }
        }
    }

    if (N > 1) {
        ++count;
    }

    cout << count << '\n';
    return 0;
}
