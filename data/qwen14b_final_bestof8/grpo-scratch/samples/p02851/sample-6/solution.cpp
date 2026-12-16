#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll N, K;
    cin >> N >> K;

    vector<ll> A(N);
    for (ll i = 0; i < N; ++i) {
        cin >> A[i];
    }

    unordered_map<ll, ll> prefix_count;
    prefix_count[0] = 1;

    ll current_sum = 0;
    ll result = 0;

    for (ll i = 0; i < N; ++i) {
        current_sum += A[i];
        ll target = (current_sum % K + K) % K;
        if (prefix_count.find(target - i % K) != prefix_count.end()) {
            result += prefix_count[target - i % K];
        }
        prefix_count[(current_sum - i) % K]++;
    }

    cout << result << endl;

    return 0;
}
