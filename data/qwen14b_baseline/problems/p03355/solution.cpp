#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

int main() {
    string s;
    int K;
    cin >> s >> K;

    vector<string> substrings;
    int n = s.size();

    // Generate all substrings
    for (int i = 0; i < n; ++i) {
        for (int j = 1; j <= n - i; ++j) {
            substrings.push_back(s.substr(i, j));
        }
    }

    // Sort substrings lexicographically
    sort(substrings.begin(), substrings.end());

    // Print the K-th lexicographically smallest substring
    cout << substrings[K - 1] << endl;

    return 0;
}
