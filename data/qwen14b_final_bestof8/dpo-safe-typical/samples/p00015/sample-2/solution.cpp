#include <bits/stdc++.h>
using namespace std;

#define REP(i, s, n) for(int i = s; i < n; ++i)

int main(){
    int n;
    cin >> n;
    while(n--){
        string s1, s2;
        cin >> s1 >> s2;
        
        int carry = 0;
        int len1 = s1.size();
        int len2 = s2.size();
        int maxlen = max(len1, len2);
        vector<char> ans(maxlen + 1, '0');
        
        REP(i, 0, maxlen){
            int sum = carry;
            if(i < len1) sum += s1[len1 - 1 - i] - '0';
            if(i < len2) sum += s2[len2 - 1 - i] - '0';
            ans[maxlen - i] = '0' + (sum % 10);
            carry = sum / 10;
        }
        if(carry != 0) ans[0] = '0' + carry;
        
        int start = (ans[0] == '0') ? 1 : 0;
        if(maxlen - start + 1 > 80) cout << "overflow\n";
        else{
            REP(i, start, maxlen + 1) cout << ans[i];
            cout << "\n";
        }
    }
    return 0;
}
