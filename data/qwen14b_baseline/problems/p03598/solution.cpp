#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

int main() {
    int N, K;
    cin >> N >> K;
    vector<int> x(N);
    for (int i = 0; i < N; ++i) {
        cin >> x[i];
    }

    // Calculate the cost for using type-A robots
    int costA = 0;
    for (int i = 0; i < N; ++i) {
        costA += 2 * x[i];
    }

    // Calculate the cost for using type-B robots
    int costB = 0;
    for (int i = 0; i < N; ++i) {
        costB += 2 * (K - x[i]);
    }

    // Calculate the cost for using a mix of type-A and type-B robots
    vector<int> sortedX = x;
    sort(sortedX.begin(), sortedX.end());
    int minCostMix = INT_MAX;
    for (int i = 0; i <= N; ++i) {
        int costMix = 0;
        for (int j = 0; j < i; ++j) {
            costMix += 2 * sortedX[j]; // Use type-A for the first i balls
        }
        for (int j = i; j < N; ++j) {
            costMix += 2 * (K - sortedX[j]); // Use type-B for the remaining balls
        }
        minCostMix = min(minCostMix, costMix);
    }

    // The minimum possible total distance is the minimum of the three costs
    int minTotalDistance = min({costA, costB, minCostMix});
    cout << minTotalDistance << endl;

    return 0;
}
