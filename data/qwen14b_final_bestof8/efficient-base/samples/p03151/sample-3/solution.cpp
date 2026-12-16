#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    vector<long long> A(N);
    vector<long long> B(N);

    long long total_A = 0;
    long long total_B = 0;

    for (int i = 0; i < N; ++i) {
        cin >> A[i];
        total_A += A[i];
    }

    for (int i = 0; i < N; ++i) {
        cin >> B[i];
        total_B += B[i];
    }

    if (total_A < total_B) {
        cout << "-1\n";
        return 0;
    }

    vector<pair<long long, long long>> diff(N);

    for (int i = 0; i < N; ++i) {
        if (A[i] > B[i]) {
            diff.push_back({B[i], A[i] - B[i]});
        }
    }

    sort(diff.begin(), diff.end());

    long long current_total = total_B;
    int changes = 0;

    for (const auto& [b, a_minus_b] : diff) {
        if (current_total >= b) {
            current_total -= b;
            changes++;
        } else {
            break;
        }
    }

    if (current_total != 0) {
        cout << "-1\n";
    } else {
        cout << N - changes << "\n";
    }

    return 0;
}
