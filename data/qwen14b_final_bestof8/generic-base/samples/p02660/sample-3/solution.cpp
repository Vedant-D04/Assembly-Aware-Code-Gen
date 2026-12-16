#include <iostream>
#include <vector>
using namespace std;

int main() {
    long long N;
    cin >> N;
    if (N == 1) {
        cout << 0;
        return 0;
    }
    long long result = 0;
    for (long long p = 2; p * p <= N; ++p) {
        if (N % p == 0) {
            ++result;
            while (N % p == 0) {
                N /= p;
            }
        }
    }
    if (N > 1) {
        ++result;
    }
    cout << result;
    return 0;
}
