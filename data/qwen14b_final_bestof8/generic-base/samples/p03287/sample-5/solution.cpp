#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    ll M;
    cin >> N >> M;

    vector<ll> A(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }

    vector<ll> prefix_sum(N + 1, 0);
    for (int i = 1; i <= N; ++i) {
        prefix_sum[i] = (prefix_sum[i - 1] + A[i - 1]) % M;
    }

    unordered_map<ll, int> count_mod;
    count_mod[0] = 1;
    ll result = 0;

    for (int i = 1; i <= N; ++i) {
        ll current_mod = prefix_sum[i];
        if (count_mod.find(current_mod) != count_mod.end()) {
            result += count_mod[current_mod];
        }
        count_mod[current_mod]++;
    }

    cout << result << '\n';

    return 0;
}
