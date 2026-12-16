#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    string S;
    cin >> S;
    long long l, r;
    cin >> l >> r;

    int n = S.size();
    string T = S + S;
    int period = 0;
    for (int i = 0; i < n; ++i) {
        if (T.substr(i, n) == S) {
            period = n - i;
            break;
        }
    }

    vector<long long> count(26, 0);
    for (long long i = max(0LL, l - 1); i < min(r, n * 2LL); ++i) {
        ++count[T[i] - 'a'];
    }

    long long full_periods = (r - l + 1) / (n * 2);
    for (int i = 0; i < 26; ++i) {
        count[i] *= full_periods;
    }

    long long remainder = (r - l + 1) % (n * 2);
    for (long long i = 0; i < remainder; ++i) {
        ++count[T[l - 1 + i] - 'a'];
    }

    for (int i = 0; i < 26; ++i) {
        cout << count[i] << (i < 25 ? ' ' : '\n');
    }

    return 0;
}
