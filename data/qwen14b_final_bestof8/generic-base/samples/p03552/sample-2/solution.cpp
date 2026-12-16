#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, Z, W;
    cin >> N >> Z >> W;
    vector<int> A(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }

    if (N == 1) {
        cout << abs(A[0] - W) << endl;
        return 0;
    }

    vector<int> dp(N + 1);
    dp[N] = abs(A[N - 1] - W);

    for (int i = N - 2; i >= 0; --i) {
        dp[i] = max(abs(A[i] - dp[i + 1]), abs(A[i] - dp[i + 2]));
    }

    cout << dp[0] << endl;
    return 0;
}
