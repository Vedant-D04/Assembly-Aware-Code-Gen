#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long N, M;
    while (cin >> N >> M) {
        if (N == 0 && M == 0) break;

        // Convert M from base N to decimal
        string strM;
        cin >> strM;
        reverse(strM.begin(), strM.end());
        M = 0;
        for (size_t i = 0; i < strM.size(); ++i) {
            int digit = isdigit(strM[i]) ? strM[i] - '0' : strM[i] - 'A' + 10;
            M = M * N + digit;
        }

        // Count trailing zeros in M! in base N
        long long count = 0;
        for (long long i = N; M / i > 0; i *= N) {
            count += M / i;
        }
        cout << count << '\n';
    }
    return 0;
}
