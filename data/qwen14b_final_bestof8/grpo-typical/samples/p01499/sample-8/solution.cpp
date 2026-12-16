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
    for(int i=0; i<n; i++){
        cin >> s[i];
    }
    sort(s.begin(), s.end());
    
    lli ans = 1;
    for(int i=0; i<n; i++){
        // Use binary search to find the first element >= s[i] - t
        int left = 0, right = n;
        while (left < right) {
            int mid = left + (right - left) / 2;
            if (s[mid] < s[i] - t) {
                left = mid + 1;
            } else {
                right = mid;
            }
        }
        ans = (ans * (i - left + 1)) % mod;
    }
    cout << ans << '\n';
    return 0;
}
