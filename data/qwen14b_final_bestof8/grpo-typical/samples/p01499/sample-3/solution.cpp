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
    for(int i = 0; i < n; i++){
        prefix_sum[i + 1] = prefix_sum[i] + (s[i] <= s[0] + t);
    }
    
    lli ans = 1;
    for(int i = 0; i < n; i++){
        int left = 0, right = n;
        while(left < right){
            int mid = left + (right - left) / 2;
            if(s[mid] >= s[i] - t){
                right = mid;
            } else {
                left = mid + 1;
            }
        }
        ans = (ans * (i - left + 1)) % mod;
    }
    cout << ans << '\n';
    return 0;
}
