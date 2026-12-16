#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main() {
    long long n, a, b, q;
    cin >> n >> a >> b >> q;

    vector<char> known(n + 1, '?');
    vector<pair<long long, long long>> duplicates(b);

    for (long long i = 0; i < a; ++i) {
        long long x;
        char c;
        cin >> x >> c;
        known[x] = c;
    }

    for (long long i = 0; i < b; ++i) {
        cin >> duplicates[i].first >> duplicates[i].second;
    }

    for (long long i = 0; i < b; ++i) {
        long long y = duplicates[i].first;
        long long h = duplicates[i].second;
        long long len = (i + 1 < b) ? (duplicates[i + 1].first - y) : (n + 1 - y);
        for (long long j = 0; j < len; ++j) {
            if (known[y + j] != '?' && known[h + j] == '?') {
                known[h + j] = known[y + j];
            } else if (known[h + j] != '?' && known[y + j] == '?') {
                known[y + j] = known[h + j];
            }
        }
    }

    string result;
    for (long long i = 0; i < q; ++i) {
        long long z;
        cin >> z;
        result += known[z];
    }

    cout << result << endl;

    return 0;
}
