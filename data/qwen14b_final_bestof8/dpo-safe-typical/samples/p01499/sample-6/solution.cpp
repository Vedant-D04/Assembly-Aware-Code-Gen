#include <iostream>
#include <vector>
using namespace std;
typedef long long int lli;
const lli mod = 1e9+7;

class FenwickTree {
public:
    FenwickTree(int n) : tree(n+1) {}

    void update(int idx, int val) {
        idx++;
        while (idx < tree.size()) {
            tree[idx] += val;
            idx += idx & -idx;
        }
    }

    lli query(int idx) {
        idx++;
        lli sum = 0;
        while (idx > 0) {
            sum += tree[idx];
            idx -= idx & -idx;
        }
        return sum;
    }

private:
    vector<lli> tree;
};

int main() {
    int n, t;
    cin >> n >> t;
    vector<int> s(n);
    for(int i = 0; i < n; i++) {
        cin >> s[i];
    }
    sort(s.begin(), s.end());

    FenwickTree ft(100001);
    lli ans = 1;
    for(int i = 0; i < n; i++) {
        lli count = ft.query(s[i]) - ft.query(max(0, s[i] - t - 1));
        ans = (ans * (count + 1)) % mod;
        ft.update(s[i], 1);
    }
    cout << ans << '\n';
    return 0;
}
