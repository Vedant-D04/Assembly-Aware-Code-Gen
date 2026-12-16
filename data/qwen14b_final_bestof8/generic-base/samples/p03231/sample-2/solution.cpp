#include <iostream>
#include <string>
#include <numeric>
using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    string S, T;
    cin >> S >> T;

    int lcm = (N * M) / gcd(N, M);
    if (lcm % N != 0 || lcm % M != 0) {
        cout << -1 << endl;
        return 0;
    }

    int len = lcm / N;
    for (int i = 0; i < len; ++i) {
        if (S[i] != T[i % (M / gcd(N, M))]) {
            cout << -1 << endl;
            return 0;
        }
    }

    cout << lcm << endl;
    return 0;
}
