#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

int main() {
    int N;
    cin >> N;
    vector<long long> A(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }

    long long total_sum = 0;
    int negative_count = 0;
    long long min_abs_value = LLONG_MAX;

    for (int i = 0; i < N; ++i) {
        total_sum += abs(A[i]);
        if (A[i] < 0) {
            ++negative_count;
        }
        min_abs_value = min(min_abs_value, abs(A[i]));
    }

    if (negative_count % 2 == 0) {
        cout << total_sum << endl;
    } else {
        cout << total_sum - 2 * min_abs_value << endl;
    }

    return 0;
}
