#include <iostream>
#include <string>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;
    string S, T;
    cin >> S >> T;

    int LCM = N * M / __gcd(N, M);
    if (LCM % N != 0 || LCM % M != 0) {
        cout << -1 << '\n';
        return 0;
    }

    bool valid = true;
    for (int i = 0; i < N && valid; ++i) {
        for (int j = i; j < LCM; j += N) {
            if (S[i] != T[j / M]) {
                valid = false;
                break;
            }
        }
    }

    for (int i = 0; i < M && valid; ++i) {
        for (int j = i; j < LCM; j += M) {
            if (T[i] != S[j / N]) {
                valid = false;
                break;
            }
        }
    }

    if (valid) {
        cout << LCM << '\n';
    } else {
        cout << -1 << '\n';
    }

    return 0;
}
