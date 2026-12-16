#include <bits/stdc++.h>
using namespace std;

#define REP(i, s, n) for(int i = s; i < n; ++i)
#define rep(i, n) REP(i, 0, n)
#define SORT(c) sort((c).begin(), (c).end())
#define IINF INT_MAX
#define LLINF LLONG_MAX

typedef long long ll;
typedef pair<int, int> ii;

int main() {
    int n;
    cin >> n;
    while (n--) {
        string s1, s2;
        cin >> s1 >> s2;

        int carry = 0;
        int maxSize = max(s1.size(), s2.size());
        string ans;
        ans.reserve(maxSize + 1); // Preallocate space to avoid multiple allocations

        for (int i = 0; i < maxSize; ++i) {
            int sum = carry;
            if (i < s1.size()) sum += s1[s1.size() - 1 - i] - '0';
            if (i < s2.size()) sum += s2[s2.size() - 1 - i] - '0';
            ans += char('0' + sum % 10);
            carry = sum / 10;
        }
        if (carry) ans += '1';

        if (ans.size() > 80) {
            cout << "overflow\n";
        } else {
            reverse(ans.begin(), ans.end());
            cout << ans << '\n';
        }
    }

    return 0;
}
