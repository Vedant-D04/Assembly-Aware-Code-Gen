#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, K;
    cin >> N >> K;

    vector<long long> A(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }

    unordered_map<int, int> remainder_count;
    remainder_count[0] = 1;

    long long current_sum = 0;
    int result = 0;

    for (int i = 0; i < N; ++i) {
        current_sum += A[i];
        int remainder = (current_sum % K + K) % K;
        int target_remainder = (remainder - (i + 1) + K) % K;
        if (remainder_count.find(target_remainder) != remainder_count.end()) {
            result += remainder_count[target_remainder];
        }
        remainder_count[remainder]++;
    }

    cout << result << '\n';

    return 0;
}
