#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>

using namespace std;

int main() {
    long long n, a, b, q;
    cin >> n >> a >> b >> q;
    
    vector<char> fixed(n + 1, '?');
    for (int i = 0; i < a; ++i) {
        int x;
        char c;
        cin >> x >> c;
        fixed[x] = c;
    }
    
    vector<pair<int, int>> duplicates;
    for (int i = 0; i < b; ++i) {
        int y, h;
        cin >> y >> h;
        duplicates.emplace_back(y, h);
    }
    
    vector<char> result(q);
    for (int i = 0; i < q; ++i) {
        int z;
        cin >> z;
        result[i] = fixed[z];
    }
    
    // Process duplicate hints
    for (const auto& [y, h] : duplicates) {
        if (h == 0) continue;
        int len = (y == b) ? n + 1 - y : duplicates[i + 1].first - y;
        for (int j = 0; j < len; ++j) {
            if (fixed[y + j] == '?' && fixed[h + j] != '?') {
                fixed[y + j] = fixed[h + j];
            }
        }
    }
    
    // Fill in the result based on the fixed positions
    for (int i = 0; i < q; ++i) {
        int z = result[i] == '?' ? -1 : result[i];
        for (int j = 0; j < b; ++j) {
            const auto& [y, h] = duplicates[j];
            if (h == 0) continue;
            int len = (y == b) ? n + 1 - y : duplicates[j + 1].first - y;
            for (int k = 0; k < len; ++k) {
                if (fixed[y + k] != '?' && (z == -1 || fixed[z] == fixed[y + k])) {
                    z = y + k;
                }
            }
        }
        result[i] = z == -1 ? '?' : fixed[z];
    }
    
    for (char c : result) {
        cout << c;
    }
    cout << endl;
    
    return 0;
}
