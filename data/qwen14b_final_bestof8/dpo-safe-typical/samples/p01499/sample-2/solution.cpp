#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long int lli;
const lli mod = 1e9+7;

lli power(lli base, lli exp) {
    lli result = 1;
    base %= mod;
    while (exp > 0) {
        if (exp & 1)
            result = (result * base) % mod;
        exp >>= 1;
        base = (base * base) % mod;
    }
    return result;
}

int main(){
    int n, t;
    cin >> n >> t;
    vector<int> s(n);
    for(int i = 0; i < n; i++) {
        cin >> s[i];
    }
    sort(s.begin(), s.end());
    
    lli ans = 1;
    for(int i = 0; i < n; i++) {
        auto it = lower_bound(s.begin(), s.end(), s[i] - t);
        int count = i - (it - s.begin()) + 1;
        ans = (ans * count) % mod;
    }
    cout << ans << '\n';
    return 0;
}
