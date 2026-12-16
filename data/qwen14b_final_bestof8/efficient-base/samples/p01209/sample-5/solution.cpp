#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

ll convert(const string& str, int base) {
    ll num = 0;
    for (char c : str) {
        if (c >= '0' && c <= '9') num = num * base + (c - '0');
        else num = num * base + (c - 'A' + 10);
    }
    return num;
}

int countTrailingZeros(int base, ll num) {
    int count = 0;
    for (int i = base; num / i > 0; i *= base) {
        count += num / i;
    }
    return count;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, base;
    string M;
    while (cin >> N >> M) {
        if (N == 0 && M == "0") break;
        base = N;
        ll num = convert(M, base);
        cout << countTrailingZeros(base, num) << '\n';
    }

    return 0;
}
