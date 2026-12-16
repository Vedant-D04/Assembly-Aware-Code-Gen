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

    // Initialize the result string with '?'
    string result(n, '?');

    // Apply fixed positions
    for (const auto& pos : fixed_positions) {
        result[pos.first - 1] = pos.second;
    }

    // Apply duplicate substrings
    for (const auto& dup : duplicate_substrings) {
        int start1 = dup.first - 1;
        int start2 = dup.second - 1;
        int len = (start1 == n - 1) ? n - start1 : duplicate_substrings[dup.first == n ? 0 : dup.first + 1].first - dup.first;
        for (int i = 0; i < len; ++i) {
            if (result[start1 + i] != '?' && result[start2 + i] != '?') {
                if (result[start1 + i] != result[start2 + i]) {
                    // This case should not happen as per the problem statement
                    // but we handle it just in case.
                    result[start1 + i] = '?';
                    result[start2 + i] = '?';
                }
            } else if (result[start1 + i] != '?') {
                result[start2 + i] = result[start1 + i];
            } else if (result[start2 + i] != '?') {
                result[start1 + i] = result[start2 + i];
            }
        }
    }

    // Prepare the output
    string output;
    for (int pos : query_positions) {
        output += result[pos - 1];
    }

    cout << output << endl;

    return 0;
}
