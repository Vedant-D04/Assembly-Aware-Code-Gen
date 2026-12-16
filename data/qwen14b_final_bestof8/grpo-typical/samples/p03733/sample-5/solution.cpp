#include <iostream>
#include <vector>

using namespace std;

typedef long long LL;

int main() {
    int n;
    LL T;
    cin >> n >> T;

    vector<LL> t(n);
    for(int i = 0; i < n; ++i) {
        cin >> t[i];
    }

    t.push_back(1000000000000LL);

    LL ans = 0;
    for(int i = 0; i < n; ++i) {
        ans += min(t[i + 1] - t[i], T);
    }

    cout << ans << '\n';

    return 0;
}
