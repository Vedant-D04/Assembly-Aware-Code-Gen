#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

int main() {
    int N, T;
    cin >> N >> T;
    vector<int> A(N);
    for (int &a : A) cin >> a;

    // Sort the prices
    sort(A.begin(), A.end());

    // Calculate the maximum profit Takahashi can achieve
    long long max_profit = 0;
    for (int i = 0; i < N - 1; ++i) {
        max_profit += (long long)(A[i + 1] - A[i]) * min(T, N - i - 1);
        T -= min(T, N - i - 1);
    }

    // Now, we need to find the minimum cost to reduce the profit by at least 1 yen
    // We will consider the smallest and largest prices to change
    int min_price = A[0];
    int max_price = A[N - 1];

    // Try to change the smallest price to a larger value
    long long cost1 = max_price - min_price;

    // Try to change the largest price to a smaller value
    long long cost2 = max_price - min_price;

    // The minimum cost to reduce the profit by at least 1 yen
    long long min_cost = min(cost1, cost2);

    cout << min_cost << endl;

    return 0;
}
