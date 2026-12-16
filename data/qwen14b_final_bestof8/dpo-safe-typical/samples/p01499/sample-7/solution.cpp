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

    lli ans = 1;
    for(int i = 0; i < n; i++){
        auto it = lower_bound(s.begin() + i - t, s.begin() + i + 1, s[i]);
        if(it != s.begin() + i + 1){
            int pos = it - s.begin();
            ans = (ans * (pos - i + 1)) % mod;
        } else {
            ans = 0;
            break;
        }
    }
    cout << ans << '\n';
    return 0;
}
