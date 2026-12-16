#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    vector<long long> A(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }

    vector<long long> prefix_sum(N + 1, 0);
    for (int i = 1; i <= N; ++i) {
        prefix_sum[i] = prefix_sum[i - 1] + A[i - 1];
    }

    unordered_map<long long, int> remainder_count;
    remainder_count[0] = 1;
    long long result = 0;

    for (int i = 1; i <= N; ++i) {
        long long current_remainder = (prefix_sum[i] % M + M) % M;
        if (remainder_count.find(current_remainder) != remainder_count.end()) {
            result += remainder_count[current_remainder];
        }
        remainder_count[current_remainder]++;
    }

    cout << result << endl;

    return 0;
}
