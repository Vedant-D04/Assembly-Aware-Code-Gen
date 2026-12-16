#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<int> vec(N), freq(100000);
    int maxi = 0;

    for (int i = 0; i < N; ++i) {
        cin >> vec[i];
        if (vec[i] > maxi) maxi = vec[i];
        freq[vec[i]]++;
    }

    int ans = max(freq[0], freq[1]);
    for (int i = 1; i <= maxi; ++i) {
        ans = max(ans, freq[i - 1] + freq[i] + freq[i + 1]);
    }

    cout << ans << '\n';
    return 0;
}
