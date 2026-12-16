#include <iostream>
#include <vector>
#include <string>
using namespace std;

int main() {
    long long n, a, b, q;
    cin >> n >> a >> b >> q;
    
    // Initialize the string with '?'
    string s(n, '?');
    
    // Read fixed position hints
    for(int i = 0; i < a; ++i) {
        int pos;
        char ch;
        cin >> pos >> ch;
        s[pos - 1] = ch;
    }
    
    // Process duplicate substring hints
    vector<pair<long long, long long>> duplicates;
    for(int i = 0; i < b; ++i) {
        long long y, h;
        cin >> y >> h;
        if(h != 0) {
            duplicates.push_back({y, h});
        } else {
            for(auto [y1, h1] : duplicates) {
                long long len = min(y - h1, n - h1 + 1);
                for(long long j = 0; j < len; ++j) {
                    if(s[y1 + j - 1] != '?' && s[h1 + j - 1] == '?') {
                        s[h1 + j - 1] = s[y1 + j - 1];
                    } else if(s[h1 + j - 1] != '?' && s[y1 + j - 1] == '?') {
                        s[y1 + j - 1] = s[h1 + j - 1];
                    }
                }
            }
            duplicates.clear();
        }
    }
    
    // Read query positions
    vector<int> queries(q);
    for(int i = 0; i < q; ++i) {
        cin >> queries[i];
    }
    
    // Output the results
    for(int i = 0; i < q; ++i) {
        cout << s[queries[i] - 1];
    }
    cout << endl;
    
    return 0;
}
