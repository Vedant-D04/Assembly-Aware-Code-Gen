#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    string A;
    cin >> A;

    vector<int> last(26, -1);
    int n = A.size();

    // Find the last occurrence of each character in the string A
    for (int i = 0; i < n; ++i) {
        last[A[i] - 'a'] = i;
    }

    // Check for the shortest non-subsequence
    string result;
    for (char c = 'a'; c <= 'z'; ++c) {
        if (last[c - 'a'] == -1) {
            result = string(1, c);
            break;
        }
    }

    if (!result.empty()) {
        cout << result << endl;
        return 0;
    }

    // If all single characters are subsequences, check for two-character strings
    for (char first = 'a'; first <= 'z'; ++first) {
        for (char second = 'a'; second <= 'z'; ++second) {
            if (last[first - 'a'] == -1 || last[second - 'a'] == -1 || last[first - 'a'] >= last[second - 'a']) {
                result = string(1, first) + string(1, second);
                break;
            }
        }
        if (!result.empty()) {
            break;
        }
    }

    cout << result << endl;
    return 0;
}
