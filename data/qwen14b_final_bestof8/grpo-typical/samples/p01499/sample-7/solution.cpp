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
    
    // Precompute lower bounds
    vector<int> lb(n);
    for(int i = 0; i < n; i++){
        int target = s[i] - t;
        auto it = lower_bound(s.begin(), s.end(), target);
        lb[i] = it - s.begin();
    }
    
    lli ans = 1;
    for(int i = 0; i < n; i++){
        ans = (ans * (i - lb[i] + 1)) % mod;
    }
    cout << ans << '\n';
    return 0;
}
