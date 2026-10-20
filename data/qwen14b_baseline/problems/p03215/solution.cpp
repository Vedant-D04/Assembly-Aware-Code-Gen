#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int N, K;
    cin >> N >> K;
    vector<int> a(N);
    for (int i = 0; i < N; ++i) {
        cin >> a[i];
    }

    // Calculate all possible contiguous subsequence sums
    vector<int> sums;
    for (int i = 0; i < N; ++i) {
        int sum = 0;
        for (int j = i; j < N; ++j) {
            sum += a[j];
            sums.push_back(sum);
        }
    }

    // Sort sums in descending order
    sort(sums.begin(), sums.end(), greater<int>());

    // Take the top K sums
    vector<int> topK(K);
    for (int i = 0; i < K; ++i) {
        topK[i] = sums[i];
    }

    // Calculate the bitwise AND of the top K sums
    int result = topK[0];
    for (int i = 1; i < K; ++i) {
        result &= topK[i];
    }

    cout << result << endl;
    return 0;
}
