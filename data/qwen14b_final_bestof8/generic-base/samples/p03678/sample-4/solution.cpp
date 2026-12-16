#include <iostream>
#include <vector>
#include <string>

using namespace std;

vector<int> count_occurrences(const string& s, long long l, long long r) {
    int n = s.size() / 2;
    vector<int> count(26, 0);
    
    // Calculate the effective range within the repeating pattern
    long long start = (l - 1) % n;
    long long end = (r - 1) % n;
    long long full_cycles = (r - l + 1) / n;
    
    // Count occurrences in full cycles
    for (int i = 0; i < 26; ++i) {
        count[i] += full_cycles * count_if(s.begin(), s.end(), [i](char c) { return c - 'a' == i; });
    }
    
    // Count occurrences in the partial cycle at the start
    for (long long i = start; i <= min(end, n - 1); ++i) {
        ++count[s[i] - 'a'];
    }
    
    // Count occurrences in the partial cycle at the end
    if (end < start) {
        for (long long i = 0; i <= end; ++i) {
            ++count[s[i] - 'a'];
        }
    }
    
    return count;
}

int main() {
    string s;
    long long l, r;
    cin >> s >> l >> r;
    
    vector<int> result = count_occurrences(s, l, r);
    
    for (int i = 0; i < 26; ++i) {
        cout << result[i];
        if (i < 25) cout << " ";
    }
    cout << endl;
    
    return 0;
}
