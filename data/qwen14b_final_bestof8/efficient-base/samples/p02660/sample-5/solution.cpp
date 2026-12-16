#include <iostream>
#include <cmath>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long N;
    cin >> N;

    if (N == 1) {
        cout << 0 << '\n';
        return 0;
    }

    int count = 0;
    for (long long i = 2; i <= sqrt(N); ++i) {
        if (N % i == 0) {
            int e = 0;
            while (N % i == 0) {
                N /= i;
                ++e;
            }
            ++count;
        }
    }
    if (N > 1) {
        ++count;
    }

    cout << count << '\n';
    return 0;
}
