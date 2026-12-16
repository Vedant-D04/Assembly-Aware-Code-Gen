#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    cin >> N;
    string s;
    cin >> s;

    long long ans = 0;
    long long count1 = 0;

    for (char c : s) {
        if (c == '1') {
            count1++;
        } else {
            if (count1 >= 2) {
                ans += count1 / 2;
                count1 -= count1 / 2 * 2;
            }
        }
    }

    // Handle remaining '1's at the end
    if (count1 >= 2) {
        ans += count1 / 2;
    }

    cout << ans << '\n';

    return 0;
}
