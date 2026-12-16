#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    ll M;
    cin >> N >> M;

    vector<ll> A(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }

    vector<ll> prefix_sum(N + 1, 0);
    for (int i = 1; i <= N; ++i) {
        prefix_sum[i] = prefix_sum[i - 1] + A[i - 1];
    }

    unordered_map<ll, int> remainder_count;
    remainder_count[0] = 1;
    ll count = 0;

    for (int i = 1; i <= N; ++i) {
        ll current_remainder = (prefix_sum[i] % M + M) % M;
        if (remainder_count.find(current_remainder) != remainder_count.end()) {
            count += remainder_count[current_remainder];
        }
        remainder_count[current_remainder]++;
    }

    cout << count << endl;

    return 0;
}
