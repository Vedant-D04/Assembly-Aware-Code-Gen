#include <iostream>
#include <vector>
using namespace std;

long long max_operations(long long N) {
    long long result = 0;
    for (long long p = 2; p * p <= N; ++p) {
        int e = 0;
        while (N % p == 0) {
            N /= p;
            ++e;
        }
        if (e > 0) {
            ++result;
        }
    }
    if (N > 1) {
        ++result;
    }
    return result;
}

int main() {
    long long N;
    cin >> N;
    cout << max_operations(N) << endl;
    return 0;
}
