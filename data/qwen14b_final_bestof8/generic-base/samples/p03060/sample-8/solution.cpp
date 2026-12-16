#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    vector<int> V(N), C(N);
    for (int i = 0; i < N; ++i) cin >> V[i];
    for (int i = 0; i < N; ++i) cin >> C[i];

    int max_diff = 0;
    for (int mask = 0; mask < (1 << N); ++mask) {
        int X = 0, Y = 0;
        for (int j = 0; j < N; ++j) {
            if (mask & (1 << j)) {
                X += V[j];
                Y += C[j];
            }
        }
        max_diff = max(max_diff, X - Y);
    }

    cout << max_diff << endl;
    return 0;
}
