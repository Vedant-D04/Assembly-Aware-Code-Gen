#include <iostream>
#include <cmath>

using namespace std;

long long maxOperations(long long N) {
    if (N == 1) return 0;
    
    long long result = 0;
    long long limit = static_cast<long long>(sqrt(N)) + 1;
    
    for (long long p = 2; p <= limit; ++p) {
        if (N % p == 0) {
            result++;
            while (N % p == 0) {
                N /= p;
            }
        }
    }
    
    if (N > 1) {
        result++;
    }
    
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    long long N;
    cin >> N;
    
    cout << maxOperations(N) << '\n';
    
    return 0;
}
