#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

int main() {
    int N;
    cin >> N;
    vector<int> a(N);
    for (int i = 0; i < N; ++i) {
        cin >> a[i];
    }

    int min_cost = INT_MAX;
    for (int target = -100; target <= 100; ++target) {
        int cost = 0;
        for (int i = 0; i < N; ++i) {
            cost += (a[i] - target) * (a[i] - target);
        }
        min_cost = min(min_cost, cost);
    }

    cout << min_cost << endl;
    return 0;
}
