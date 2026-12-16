#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    string S, T;
    cin >> S >> T;

    int LCM = N * M / __gcd(N, M);

    vector<char> candidate(LCM, 'a');
    bool possible = true;

    for (int i = 0; i < N; ++i) {
        if (candidate[i * (LCM / N)] != 'a' && candidate[i * (LCM / N)] != S[i]) {
            possible = false;
            break;
        }
        candidate[i * (LCM / N)] = S[i];
    }

    for (int i = 0; i < M; ++i) {
        if (candidate[i * (LCM / M)] != 'a' && candidate[i * (LCM / M)] != T[i]) {
            possible = false;
            break;
        }
        candidate[i * (LCM / M)] = T[i];
    }

    if (possible) {
        cout << LCM << endl;
    } else {
        cout << -1 << endl;
    }

    return 0;
}
