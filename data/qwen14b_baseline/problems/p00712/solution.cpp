#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    vector<int> p, q, a, n;
    int pi, qi, ai, ni;
    while (cin >> pi >> qi >> ai >> ni) {
        if (pi == 0 && qi == 0 && ai == 0 && ni == 0) break;
        p.push_back(pi);
        q.push_back(qi);
        a.push_back(ai);
        n.push_back(ni);
    }

    for (size_t i = 0; i < p.size(); ++i) {
        int pi = p[i], qi = q[i], ai = a[i], ni = n[i];
        vector<vector<int>> dp(ni + 1, vector<int>(ai + 1, 0));
        dp[0][1] = 1;

        for (int j = 1; j <= ni; ++j) {
            for (int k = 1; k <= ai; ++k) {
                dp[j][k] = dp[j - 1][k];
                if (k * qi <= ai) {
                    dp[j][k] += dp[j - 1][k / qi];
                }
            }
        }

        int result = 0;
        for (int k = 1; k <= ai; ++k) {
            if (k * qi <= ai) {
                result += dp[ni][k];
            }
        }

        cout << result << endl;
    }

    return 0;
}
