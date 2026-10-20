#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool canLoadPackages(int n, int k, vector<int>& weights, int maxLoad) {
    int currentLoad = 0;
    int truckCount = 1;

    for (int i = 0; i < n; ++i) {
        if (weights[i] > maxLoad) {
            return false;
        }
        if (currentLoad + weights[i] > maxLoad) {
            ++truckCount;
            currentLoad = weights[i];
            if (truckCount > k) {
                return false;
            }
        } else {
            currentLoad += weights[i];
        }
    }
    return true;
}

int findMinMaxLoad(int n, int k, vector<int>& weights) {
    int left = 0;
    int right = 0;
    for (int weight : weights) {
        right += weight;
        left = max(left, weight);
    }

    while (left < right) {
        int mid = left + (right - left) / 2;
        if (canLoadPackages(n, k, weights, mid)) {
            right = mid;
        } else {
            left = mid + 1;
        }
    }
    return left;
}

int main() {
    int n, k;
    cin >> n >> k;
    vector<int> weights(n);
    for (int i = 0; i < n; ++i) {
        cin >> weights[i];
    }

    int result = findMinMaxLoad(n, k, weights);
    cout << result << endl;

    return 0;
}
