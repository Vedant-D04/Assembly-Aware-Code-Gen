#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

int longestHiddenAnagram(const string& s1, const string& s2) {
    int n = s1.size();
    int m = s2.size();
    int maxLength = 0;

    // Function to count frequency of each character in a string
    auto countFreq = [](const string& str, int start, int end) {
        vector<int> freq(26, 0);
        for (int i = start; i <= end; ++i) {
            freq[str[i] - 'a']++;
        }
        return freq;
    };

    // Check all possible substrings of s1
    for (int len = 1; len <= n; ++len) {
        for (int i = 0; i <= n - len; ++i) {
            vector<int> freq1 = countFreq(s1, i, i + len - 1);

            // Check all possible substrings of s2 with the same length
            for (int j = 0; j <= m - len; ++j) {
                vector<int> freq2 = countFreq(s2, j, j + len - 1);

                // Compare frequencies
                if (freq1 == freq2) {
                    maxLength = max(maxLength, len);
                }
            }
        }
    }

    return maxLength;
}

int main() {
    string s1, s2;
    cin >> s1 >> s2;
    cout << longestHiddenAnagram(s1, s2) << endl;
    return 0;
}
