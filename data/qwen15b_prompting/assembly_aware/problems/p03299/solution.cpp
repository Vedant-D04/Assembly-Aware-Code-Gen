#include <iostream>
#include <vector>
using namespace std;

const int MOD = 1e9 + 7;

long long pow(long long x, long long y) {
    if (y == 0) return 1;
    long long half = pow(x, y / 2);
    if (y % 2 == 0) return (half * half) % MOD;
    else return (x * half * half) % MOD;
}

int main() {
    int N;
    cin >> N;
    vector<int> h(N);
    for (int i = 0; i < N; ++i) {
        cin >> h[i];
    }

    // Calculate the number of ways to paint the grid
    long long result = 1;
    for (int i = 0; i < N; ++i) {
        result = (result * pow(2, h[i])) % MOD;
    }

    cout << result << endl;

    return 0;
}
