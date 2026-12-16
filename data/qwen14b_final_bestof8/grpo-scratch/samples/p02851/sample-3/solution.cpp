#include <iostream>
#include <vector>

using namespace std;

int main() {
    long long N, K;
    cin >> N >> K;
    vector<long long> A(N);
    for (long long i = 0; i < N; ++i) {
        cin >> A[i];
    }

    vector<long long> prefix_sum(N + 1, 0);
    for (long long i = 0; i < N; ++i) {
        prefix_sum[i + 1] = (prefix_sum[i] + A[i]) % K;
    }

    vector<long long> count(K, 0);
    long long result = 0;

    for (long long i = 0; i <= N; ++i) {
        long long current = prefix_sum[i];
        long long target = (current - i + K) % K;
        result += count[target];
        count[current]++;
    }

    cout << result << endl;

    return 0;
}
