#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

typedef long long ll;

struct Participant {
    ll height, power;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;
    vector<Participant> p(n);
    for (int i = 0; i < n; ++i) {
        cin >> p[i].height >> p[i].power;
    }

    // Sort participants by (height + power)
    sort(p.begin(), p.end(), [](const Participant &a, const Participant &b) {
        return a.height + a.power < b.height + b.power;
    });

    ll dp[5051] = {};
    dp[0] = 0;

    for (int i = 0; i < n; ++i) {
        ll height = p[i].height;
        ll power = p[i].power;
        for (int j = n; j >= 0; --j) {
            if (dp[j] <= height) {
                dp[j + 1] = max(dp[j + 1], dp[j] + power);
            }
        }
    }

    int res = 0;
    for (int i = 0; i <= n; ++i) {
        if (dp[i] != 0) {
            res = i;
        }
    }

    cout << res << '\n';

    return 0;
}
