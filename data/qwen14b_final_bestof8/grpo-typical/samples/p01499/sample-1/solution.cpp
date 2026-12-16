#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long int lli;
const lli mod = 1e9+7;

int main(){
    int n, t;
    cin >> n >> t;
    vector<int> s(n);
    for(int i = 0; i < n; i++){
        cin >> s[i];
    }
    sort(s.begin(), s.end());

    vector<int> prefix_sum(n + 1, 0);
    for(int i = 1; i <= n; i++){
        prefix_sum[i] = prefix_sum[i - 1] + (s[i - 1] >= s[i - t - 1]);
    }

    lli ans = 1;
    for(int i = 0; i < n; i++){
        int valid_count = prefix_sum[min(i + 1, n)] - prefix_sum[max(0, i - t)];
        ans = (ans * valid_count) % mod;
    }
    cout << ans << '\n';
    return 0;
}
