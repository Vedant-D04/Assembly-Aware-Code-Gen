#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, K;
    cin >> N >> K;

    vector<pair<int, int>> operations(N);
    for (int i = 0; i < N; ++i) {
        cin >> operations[i].first >> operations[i].second;
    }

    // Sort operations based on the value of a_i
    sort(operations.begin(), operations.end());

    int count = 0;
    for (const auto& op : operations) {
        count += op.second;
        if (count >= K) {
            cout << op.first << endl;
            return 0;
        }
    }

    return 0;
}
