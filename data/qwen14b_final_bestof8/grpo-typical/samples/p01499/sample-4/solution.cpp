#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long int lli;
const lli mod = 1e9 + 7;

lli bin_search(const vector<int>& s, int target, int left, int right) {
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (s[mid] < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return left;
}

int main() {
    int n, t;
    cin >> n >> t;
    vector<int> s(n);
    for (int i = 0; i < n; i++) {
        cin >> s[i];
    }
    sort(s.begin(), s.end());

    lli ans = 1;
    for (int i = 0; i < n; i++) {
        lli pos = bin_search(s, s[i] - t, 0, i - 1);
        ans = (ans * (i - pos + 1)) % mod;
    }
    cout << ans << '\n';
    return 0;
}
