#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    int n;
    cin >> n;
    while (n--) {
        string s1, s2;
        cin >> s1 >> s2;

        int carry = 0;
        vector<int> ans(max(s1.size(), s2.size()) + 1);

        for (size_t i = 0; i < s1.size() || i < s2.size(); ++i) {
            int sum = carry;
            if (i < s1.size()) sum += s1[s1.size() - 1 - i] - '0';
            if (i < s2.size()) sum += s2[s2.size() - 1 - i] - '0';
            ans[i] = sum % 10;
            carry = sum / 10;
        }
        if (carry > 0) ans.back() = carry;

        if (ans.size() > 81 || (ans.size() == 81 && ans.back() > 0)) {
            cout << "overflow\n";
        } else {
            bool leading_zero = true;
            for (auto it = ans.rbegin(); it != ans.rend(); ++it) {
                if (*it != 0 || !leading_zero) {
                    cout << *it;
                    leading_zero = false;
                }
            }
            cout << '\n';
        }
    }

    return 0;
}
