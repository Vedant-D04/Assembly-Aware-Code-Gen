#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, K;
    cin >> N >> K;
    vector<int> P(N);
    for (int i = 0; i < N; ++i) {
        cin >> P[i];
    }

    int result = 0;
    for (int i = 0; i <= N - K; ++i) {
        vector<int> subarray(P.begin() + i, P.begin() + i + K);
        sort(subarray.begin(), subarray.end());
        do {
            vector<int> new_permutation = P;
            for (int j = 0; j < K; ++j) {
                new_permutation[i + j] = subarray[j];
            }
            result++;
        } while (next_permutation(subarray.begin(), subarray.end()));
    }

    cout << result << endl;
    return 0;
}
