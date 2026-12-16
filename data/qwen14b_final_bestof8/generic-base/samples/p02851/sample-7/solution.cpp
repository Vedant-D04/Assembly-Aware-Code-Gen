#include <iostream>
#include <vector>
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

    long long ans = 0;
    long long sum = 0;
    vector<int> prefix_count(K, 0);
    prefix_count[0] = 1;

    for (int i = 0; i < N; ++i) {
        sum += A[i];
        sum %= K;
        int target = (sum - (i + 1) + K) % K;
        ans += prefix_count[target];
        prefix_count[sum]++;
    }

    cout << ans << '\n';

    return 0;
}
