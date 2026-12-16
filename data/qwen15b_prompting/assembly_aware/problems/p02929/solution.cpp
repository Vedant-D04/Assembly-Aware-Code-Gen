#include <iostream>
#include <vector>
using namespace std;

const int MOD = 1e9 + 7;

int main() {
    int N;
    cin >> N;
    string S;
    cin >> S;

    vector<int> cnt(2);
    for (char c : S) {
        cnt[c == 'W' ? 0 : 1]++;
    }

    long long ans = 1;
    for (int i = 0; i < N; ++i) {
        if (cnt[0] > cnt[1]) {
            swap(cnt[0], cnt[1]);
        }
        ans = (ans * (cnt[0] + 1)) % MOD;
        cnt[0]--;
    }

    cout << ans << endl;
    return 0;
}
