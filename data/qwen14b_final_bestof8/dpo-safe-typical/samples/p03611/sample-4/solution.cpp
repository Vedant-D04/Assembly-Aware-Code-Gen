#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    
    map<int, int> freq;
    int maxi = 0;

    for (int i = 0; i < N; ++i) {
        int x;
        cin >> x;
        freq[x]++;
        if (x > maxi) maxi = x;
    }

    int ans = 0;
    for (auto& [k, v] : freq) {
        int cnt = v;
        if (freq.count(k - 1)) cnt += freq[k - 1];
        if (freq.count(k + 1)) cnt += freq[k + 1];
        ans = max(ans, cnt);
    }

    cout << ans << '\n';
    return 0;
}
