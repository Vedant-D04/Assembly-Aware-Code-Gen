#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MOD = 1e9 + 7;

int main() {
    int N, M;
    cin >> N >> M;
    vector<int> A(N);
    vector<int> B(M);
    for (int &a : A) cin >> a;
    for (int &b : B) cin >> b;

    // Check if the maximum values are consistent
    vector<int> max_row(N, 0);
    vector<int> max_col(M, 0);
    for (int i = 0; i < N; ++i) {
        max_row[i] = A[i];
    }
    for (int j = 0; j < M; ++j) {
        max_col[j] = B[j];
    }

    // Sort the arrays
    sort(max_row.begin(), max_row.end());
    sort(max_col.begin(), max_col.end());

    // Check if the largest element in max_row is equal to the largest element in max_col
    if (max_row.back() != max_col.back()) {
        cout << 0 << endl;
        return 0;
    }

    // Calculate the number of ways
    long long result = 1;
    int max_value = max_row.back();
    int count_max_value_in_A = 0;
    int count_max_value_in_B = 0;

    for (int a : A) {
        if (a == max_value) count_max_value_in_A++;
    }
    for (int b : B) {
        if (b == max_value) count_max_value_in_B++;
    }

    if (count_max_value_in_A > 1 || count_max_value_in_B > 1) {
        cout << 0 << endl;
        return 0;
    }

    // Calculate the number of ways to arrange the remaining numbers
    int total_numbers = N * M - 1;
    int remaining_numbers = total_numbers - (count_max_value_in_A + count_max_value_in_B - 1);

    for (int i = 1; i <= remaining_numbers; ++i) {
        result = (result * i) % MOD;
    }

    cout << result << endl;
    return 0;
}
