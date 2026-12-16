#include <iostream>
#include <string>
#include <numeric>

using namespace std;

int main() {
    int N, M;
    string S, T;
    cin >> N >> M >> S >> T;

    // Calculate the least common multiple (LCM) of N and M
    long long LCM = (N * 1LL * M) / __gcd(N, M);

    // Check if a good string can exist
    if (LCM % N != 0 || LCM % M != 0) {
        cout << -1 << endl;
        return 0;
    }

    // Check if we can construct the string
    bool possible = true;
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < M; ++j) {
            int pos1 = i * (LCM / N) + j;
            int pos2 = j * (LCM / M) + i;
            if (pos1 >= LCM || pos2 >= LCM) {
                possible = false;
                break;
            }
            if (pos1 != pos2) {
                possible = false;
                break;
            }
        }
        if (!possible) break;
    }

    if (possible) {
        cout << LCM << endl;
    } else {
        cout << -1 << endl;
    }

    return 0;
}
