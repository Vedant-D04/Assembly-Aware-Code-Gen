#include <bits/stdc++.h>
using namespace std;

#define REP(i,s,n) for(int i=s;i<n;++i)
#define rep(i,n) REP(i,0,n)

int main() {
    int n;
    cin >> n;
    while (n--) {
        string s1, s2;
        cin >> s1 >> s2;
        
        int carry = 0;
        int mini = min(s1.size(), s2.size());
        int maxi = max(s1.size(), s2.size());
        string ans = "";
        
        for (int i = 0; i < maxi; ++i) {
            int sum = carry;
            if (i < s1.size()) sum += s1[s1.size() - 1 - i] - '0';
            if (i < s2.size()) sum += s2[s2.size() - 1 - i] - '0';
            ans += '0' + sum % 10;
            carry = sum / 10;
        }
        if (carry != 0) ans += '0' + carry;
        reverse(ans.begin(), ans.end());
        if (ans.size() <= 80) cout << ans << '\n';
        else cout << "overflow" << '\n';
    }
    
    return 0;
}
