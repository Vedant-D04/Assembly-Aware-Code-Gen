#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <numeric>

using namespace std;

bool isGood(string& s, string& t) {
    int n = s.size(), m = t.size();
    int l = gcd(n, m);
    
    // Check if L is divisible by both N and M
    if (l == 0 || n % l != 0 || m % l != 0) return false;
    
    // Concatenate the required substrings
    vector<string> substrings;
    for (int i = 0; i < n / l; ++i) {
        substrings.push_back(s.substr(i * l, l));
        substrings.push_back(t.substr(i * l, l));
    }
    
    // Sort the substrings to check for uniqueness
    sort(substrings.begin(), substrings.end());
    
    // Check if there are duplicate substrings
    for (size_t i = 1; i < substrings.size(); ++i) {
        if (substrings[i] == substrings[i - 1]) return false;
    }
    
    // Calculate the length of the shortest good string
    return substrings[0].size() * n + substrings[0].size() * m;
}

int main() {
    int n, m;
    cin >> n >> m;
    string s, t;
    cin >> s >> t;
    
    if (!isGood(s, t)) {
        cout << -1 << endl;
    } else {
        cout << isGood(s, t) << endl;
    }
    
    return 0;
}
