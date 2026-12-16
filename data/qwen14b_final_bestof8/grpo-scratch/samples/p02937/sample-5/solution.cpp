#include <iostream>
#include <string>
#include <vector>

using namespace std;

bool isSubsequence(const string& s, const string& t) {
    int m = s.size(), n = t.size();
    int j = 0;
    for (int i = 0; i < m && j < n; ++i) {
        if (s[i] == t[j]) {
            ++j;
        }
    }
    return j == n;
}

long long findMinimumI(const string& s, const string& t) {
    long long len_s = s.size();
    long long len_t = t.size();
    
    // Check if t is a subsequence of s repeated once
    if (isSubsequence(s, t)) {
        return len_t;
    }
    
    // Try to find the smallest i such that t is a subsequence of s repeated i times
    for (long long i = 2; i <= len_s; ++i) {
        string s_i = s.substr(0, i);
        if (isSubsequence(s_i, t)) {
            return i;
        }
    }
    
    // If no such i is found, return -1
    return -1;
}

int main() {
    string s, t;
    cin >> s >> t;
    
    long long result = findMinimumI(s, t);
    cout << result << endl;
    
    return 0;
}
