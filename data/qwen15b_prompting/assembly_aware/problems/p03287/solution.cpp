#include <iostream>
#include <vector>
#include <numeric>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;

    vector<int> A(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }

    long long total_sum = accumulate(A.begin(), A.end(), 0LL);

    // Calculate prefix sums
    vector<long long> prefix_sum(N + 1);
    partial_sum(A.begin(), A.end(), prefix_sum.begin());

    // Use a map to store the frequency of prefix sums modulo M
    unordered_map<long long, int> freq;
    freq[0] = 1; // Base case: sum 0 has one way to achieve it (empty range)

    int result = 0;
    for (int i = 1; i <= N; ++i) {
        long long current_sum = prefix_sum[i] % M;
        if (freq.count(current_sum)) {
            result += freq[current_sum];
        }
        freq[(current_sum + total_sum) % M]++;
    }

    cout << result << endl;

    return 0;
}
