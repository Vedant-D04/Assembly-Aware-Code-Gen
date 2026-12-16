#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;
    int Q;
    cin >> Q;

    vector<int> operations(Q);
    for (int i = 0; i < Q; ++i) {
        cin >> operations[i];
    }

    // Count occurrences of each number in the operations
    unordered_map<int, int> countMap;
    for (int num : operations) {
        countMap[num]++;
    }

    // Check if all counts are multiples of N
    bool possible = true;
    for (const auto& [num, count] : countMap) {
        if (count % N != 0) {
            possible = false;
            break;
        }
    }

    cout << (possible ? "Yes" : "No") << endl;

    return 0;
}
