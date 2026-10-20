#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <unordered_map>

using namespace std;

string commonString(const vector<string>& strings) {
    unordered_map<char, int> charCount;
    
    // Count the minimum frequency of each character across all strings
    for (const auto& str : strings) {
        unordered_map<char, int> currentCount;
        for (char c : str) {
            currentCount[c]++;
        }
        for (const auto& [c, count] : currentCount) {
            if (charCount.find(c) == charCount.end() || count < charCount[c]) {
                charCount[c] = count;
            }
        }
    }
    
    // Construct the common string based on the minimum frequencies
    string result;
    for (const auto& [c, count] : charCount) {
        result += string(count, c);
    }
    
    // Sort the result to ensure lexicographical order
    sort(result.begin(), result.end());
    
    return result;
}

int main() {
    int n;
    cin >> n;
    vector<string> strings(n);
    for (int i = 0; i < n; ++i) {
        cin >> strings[i];
    }
    
    string result = commonString(strings);
    cout << result << endl;
    
    return 0;
}
