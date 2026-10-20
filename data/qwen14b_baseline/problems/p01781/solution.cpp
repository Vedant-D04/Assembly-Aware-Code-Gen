#include <iostream>
#include <vector>

using namespace std;

int main() {
    long long X, Y, Z, A, B, C, N;
    cin >> X >> Y >> Z >> A >> B >> C >> N;

    vector<long long> colorCount(N, 0);

    for (long long x = 0; x < X; ++x) {
        for (long long y = 0; y < Y; ++y) {
            for (long long z = 0; z < Z; ++z) {
                long long distance = abs(x - A) + abs(y - B) + abs(z - C);
                colorCount[distance % N]++;
            }
        }
    }

    for (long long i = 0; i < N; ++i) {
        cout << colorCount[i];
        if (i < N - 1) {
            cout << " ";
        }
    }
    cout << endl;

    return 0;
}
