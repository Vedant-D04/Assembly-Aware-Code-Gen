#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Function to calculate the number of occurrences of each letter in a substring
vector<int> countOccurrences(const string& s, int start, int end) {
    vector<int> counts(26, 0);
    for (int i = start; i <= end; ++i) {
        counts[s[i] - 'a']++;
    }
    return counts;
}

// Function to compute the power of a string
string powerString(const string& s, long long exponent) {
    if (exponent == 0) {
        return "";
    }
    string result = s;
    for (long long i = 1; i < exponent; ++i) {
        result += s;
    }
    return result;
}

// Main function to solve the problem
int main() {
    string s;
    cin >> s;
    int l, r;
    cin >> l >> r;

    // Compute f^(10^100)(S)
    string f = powerString(s, 100);

    // Calculate the number of occurrences of each letter in the specified range
    vector<int> counts = countOccurrences(f, l - 1, r - 1);

    // Print the results
    for (int i = 0; i < 26; ++i) {
        cout << counts[i] << " ";
    }

    return 0;
}
