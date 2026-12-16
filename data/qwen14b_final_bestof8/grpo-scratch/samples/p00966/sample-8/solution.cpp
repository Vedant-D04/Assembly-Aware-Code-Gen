#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>

using namespace std;

int main() {
    int n, a, b, q;
    cin >> n >> a >> b >> q;
    
    // Initialize the secret string with '?'
    string secret(n, '?');
    
    // Process the hints on specific positions
    for (int i = 0; i < a; ++i) {
        int x;
        char c;
        cin >> x >> c;
        secret[x - 1] = c;
    }
    
    // Process the hints on duplicated substrings
    vector<pair<int, int>> duplicates;
    for (int i = 0; i < b; ++i) {
        int y, h;
        cin >> y >> h;
        duplicates.emplace_back(y, h);
    }
    
    // Process the queries
    vector<int> queries(q);
    for (int i = 0; i < q; ++i) {
        cin >> queries[i];
    }
    
    // Determine the letters based on duplicated substrings
    for (const auto& dup : duplicates) {
        int y = dup.first;
        int h = dup.second;
        int len = (y == n) ? n - h + 1 : y - h;
        for (int j = 0; j < len; ++j) {
            if (h + j > 0 && h + j <= n && secret[h + j - 1] != '?') {
                secret[y + j - 1] = secret[h + j - 1];
            } else if (y + j > 0 && y + j <= n && secret[y + j - 1] != '?') {
                secret[h + j - 1] = secret[y + j - 1];
            }
        }
    }
    
    // Output the result for each query
    for (int i = 0; i < q; ++i) {
        cout << secret[queries[i] - 1];
    }
    cout << endl;
    
    return 0;
}
