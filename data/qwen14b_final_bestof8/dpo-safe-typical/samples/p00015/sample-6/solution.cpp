#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false); cin.tie(NULL);
    int n;
    cin >> n;
    while(n--){
        string s1, s2;
        cin >> s1 >> s2;
        
        reverse(s1.begin(), s1.end());
        reverse(s2.begin(), s2.end());
        
        int carry = 0;
        string ans = "";
        int maxSize = max(s1.size(), s2.size());
        
        for(int i=0; i<maxSize; ++i){
            int sum = carry;
            if(i<s1.size()) sum += (s1[i]-'0');
            if(i<s2.size()) sum += (s2[i]-'0');
            ans.push_back('0'+(sum%10));
            carry = sum/10;
        }
        if(carry) ans.push_back('0'+carry);
        
        if(ans.size()>80) cout << "overflow\n";
        else{
            reverse(ans.begin(), ans.end());
            cout << ans << '\n';
        }
    }
    
    return 0;
}
