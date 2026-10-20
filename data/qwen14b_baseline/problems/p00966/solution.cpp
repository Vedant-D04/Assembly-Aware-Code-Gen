#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>

using namespace std;

int main() {
    long long n, a, b, q;
    cin >> n >> a >> b >> q;

    vector<pair<int, char>> fixed_positions(a);
    for (int i = 0; i < a; ++i) {
        cin >> fixed_positions[i].first >> fixed_positions[i].second;
    }

    vector<pair<int, int>> duplicate_substrings(b);
    for (int i = 0; i < b; ++i) {
        cin >> duplicate_substrings[i].first >> duplicate_substrings[i].second;
    }

    vector<int> query_positions(q);
    for (int i = 0; i < q; ++i) {
        cin >> query_positions[i];
    }

    // Create a map to store the fixed positions
    unordered_map<int, char> fixed_map;
    for (const auto& pos : fixed_positions) {
        fixed_map[pos.first] = pos.second;
    }

    // Create a vector to store the result
    vector<char> result(n + 1, '?');

    // Fill in the fixed positions
    for (const auto& pos : fixed_positions) {
        result[pos.first] = pos.second;
    }

    // Process the duplicate substrings
    for (const auto& dup : duplicate_substrings) {
        int start1 = dup.first;
        int start2 = dup.second;
        int len = start1 - start2;
        for (int i = 0; i < len; ++i) {
            if (result[start1 + i] == '?' && result[start2 + i] != '?') {
                result[start1 + i] = result[start2 + i];
            } else if (result[start2 + i] == '?' && result[start1 + i] != '?') {
                result[start2 + i] = result[start1 + i];
            }
        }
    }

    // Output the result for the queried positions
    for (int i = 0; i < q; ++i) {
        cout << result[query_positions[i]];
    }
    cout << endl;

    return 0;
}
