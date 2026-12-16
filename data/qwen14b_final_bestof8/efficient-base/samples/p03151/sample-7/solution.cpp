#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    vector<long long> A(N), B(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }
    for (int i = 0; i < N; ++i) {
        cin >> B[i];
    }

    long long total_A = 0, total_B = 0;
    int changes = 0;

    for (int i = 0; i < N; ++i) {
        total_A += A[i];
        total_B += B[i];
    }

    if (total_A < total_B) {
        cout << "-1\n";
        return 0;
    }

    vector<pair<long long, long long>> diff;
    for (int i = 0; i < N; ++i) {
        if (A[i] > B[i]) {
            diff.emplace_back(A[i] - B[i], i);
        }
    }

    sort(diff.begin(), diff.end(), greater<>());

    long long current_sum = total_B;
    for (const auto& [d, idx] : diff) {
        if (current_sum >= total_A) {
            break;
        }
        current_sum += d;
        ++changes;
    }

    if (current_sum < total_A) {
        cout << "-1\n";
    } else {
        cout << changes << "\n";
    }

    return 0;
}
