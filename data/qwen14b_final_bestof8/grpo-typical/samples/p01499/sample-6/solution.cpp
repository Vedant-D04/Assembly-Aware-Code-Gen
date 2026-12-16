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
    for(int i = 0; i < n; i++) {
        cin >> s[i];
    }
    sort(s.begin(), s.end());
    
    lli ans = 1;
    for(int i = 0; i < n; i++) {
        int count = 0;
        for(int j = 0; j < i; j++) {
            if(s[j] >= s[i] - t) {
                count++;
            }
        }
        ans = (ans * (count + 1)) % mod;
    }
    cout << ans << '\n';
    return 0;
}
