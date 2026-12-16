#include <bits/stdc++.h>
using namespace std;

#define REP(i, s, n) for (int i = s; i < n; ++i)
#define rep(i, n) REP(i, 0, n)

int main() {
    int n;
    cin >> n;
    while (n--) {
        string s1, s2;
        cin >> s1 >> s2;

        int carry = 0;
        int maxi = max(s1.size(), s2.size());
        string ans;
        ans.reserve(maxi + 1); // Reserve space for potential carry

        for (int i = 0; i < maxi; i += 2) {
            int sum1 = carry;
            int sum2 = 0;
            if (i < s1.size()) sum1 += s1[s1.size() - 1 - i] - '0';
            if (i + 1 < s1.size()) sum1 += s1[s1.size() - 2 - i] - '0';
            if (i < s2.size()) sum2 += s2[s2.size() - 1 - i] - '0';
            if (i + 1 < s2.size()) sum2 += s2[s2.size() - 2 - i] - '0';

            ans += char('0' + (sum1 % 10));
            carry = sum1 / 10 + (sum2 % 10);
            ans += char('0' + (carry % 10));
            carry = carry / 10 + (sum2 / 10);
        }

        if (carry != 0) ans += char('0' + carry);

        reverse(ans.begin(), ans.end());

        if (ans.size() > 80) {
            cout << "overflow\n";
        } else {
            cout << ans << '\n';
        }
    }

    return 0;
}
