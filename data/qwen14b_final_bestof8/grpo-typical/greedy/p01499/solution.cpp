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
    int left = 0;
    for(int right = 0; right < n; right++){
        while(s[right] - s[left] > t){
            left++;
        }
        ans = (ans * (right - left + 1)) % mod;
    }
    cout << ans << '\n';
    return 0;
}
