#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

int main() {
    int N, K;
    cin >> N >> K;

    vector<int> A(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }

    unordered_map<int, int> prefixSumCount;
    prefixSumCount[0] = 1; // Base case: empty subsequence has a remainder of 0

    long long count = 0;
    int currentPrefixSum = 0;
    for (int i = 0; i < N; ++i) {
        currentPrefixSum += A[i];

        int target = (currentPrefixSum % K + K) % K; // Ensure the remainder is between 0 and K-1
        count += prefixSumCount[target];

        prefixSumCount[currentPrefixSum % K]++;
    }

    cout << count << endl;

    return 0;
}
