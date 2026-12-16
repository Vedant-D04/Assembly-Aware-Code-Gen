#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    long long K;
    cin >> N >> K;

    vector<long long> A(N);
    for(auto &x : A)
        cin >> x;

    vector<int> cnt(K, 0);
    cnt[0] = 1; // For the empty subsequence

    long long sum = 0;
    long long ans = 0;

    for(int i = 0; i < N; ++i){
        sum += A[i];
        sum %= K;
        int need = (sum - (i + 1) + K) % K;
        ans += cnt[need];
        cnt[sum]++;
    }

    cout << ans << '\n';

    return 0;
}
