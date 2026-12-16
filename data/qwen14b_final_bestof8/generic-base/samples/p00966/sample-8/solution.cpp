#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main() {
    long long n, a, b, q;
    cin >> n >> a >> b >> q;

    vector<pair<int, char>> pos_hints(a);
    for(int i = 0; i < a; ++i) {
        cin >> pos_hints[i].first >> pos_hints[i].second;
    }

    vector<pair<int, int>> dup_hints(b);
    for(int i = 0; i < b; ++i) {
        cin >> dup_hints[i].first >> dup_hints[i].second;
    }

    vector<int> query(q);
    for(int i = 0; i < q; ++i) {
        cin >> query[i];
    }

    // Initialize the result string with '?'
    string result(q, '?');

    // Fill in the positions directly from the hints
    for(const auto& ph : pos_hints) {
        for(int i = 0; i < q; ++i) {
            if(query[i] == ph.first) {
                result[i] = ph.second;
            }
        }
    }

    // Use the duplicate hints to fill in more positions
    for(const auto& dh : dup_hints) {
        int start1 = dh.first;
        int start2 = dh.second;
        int len = (start2 == 0) ? n + 1 - start1 : start2 - start1;

        for(int i = 0; i < len; ++i) {
            for(int j = 0; j < q; ++j) {
                if(query[j] == start1 + i && result[j] == '?') {
                    result[j] = '?';
                }
                if(query[j] == start2 + i && result[j] == '?') {
                    result[j] = '?';
                }
            }
        }
    }

    cout << result << endl;
    return 0;
}
