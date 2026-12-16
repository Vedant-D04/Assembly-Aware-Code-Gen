#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long int lli;
const lli mod = 1e9+7;

int main(){
    int n,t;
    cin >> n >> t;
    vector<int> s(n);
    for(int i=0; i<n; i++){
        cin >> s[i];
    }
    sort(s.begin(), s.end());
    
    lli ans = 1;
    for(int i=0; i<n; i++){
        vector<int>::iterator it;
        it = lower_bound(s.begin(), s.end(), s[i]-t);
        ans = ( ans *(i- (it-s.begin()) +1) )%mod;
    }
    cout << ans << '\n';
    return 0;
}