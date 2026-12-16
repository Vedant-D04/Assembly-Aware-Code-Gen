#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<ll> A(n);
    vector<ll> B(n);
    ll total_A = 0;
    ll total_B = 0;

    for (int i = 0; i < n; ++i) {
        cin >> A[i];
        total_A += A[i];
    }
    for (int i = 0; i < n; ++i) {
        cin >> B[i];
        total_B += B[i];
    }

    if (total_A < total_B) {
        cout << -1 << '\n';
        return 0;
    }

    priority_queue<ll, vector<ll>, greater<ll>> pq;
    for (int i = 0; i < n; ++i) {
        if (A[i] > B[i]) {
            pq.push(A[i] - B[i]);
        }
    }

    ll excess = total_A - total_B;
    int changes = 0;

    while (!pq.empty() && excess > 0) {
        ll diff = pq.top();
        pq.pop();
        if (diff <= excess) {
            excess -= diff;
            changes++;
        } else {
            break;
        }
    }

    if (excess == 0) {
        cout << changes << '\n';
    } else {
        cout << -1 << '\n';
    }

    return 0;
}
