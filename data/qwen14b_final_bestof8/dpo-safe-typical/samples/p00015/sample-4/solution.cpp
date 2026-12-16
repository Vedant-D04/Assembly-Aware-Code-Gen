#include<bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    int n;
    cin >> n;
    
    while(n--){
        string s1, s2;
        cin >> s1 >> s2;
        
        int maxSize = max(s1.size(), s2.size());
        string ans(maxSize + 1, '0'); // Preallocate space for the result
        
        int carry = 0;
        for(int i = 0; i < maxSize || carry > 0; ++i){
            int sum = carry;
            if(i < s1.size()) sum += s1[s1.size() - 1 - i] - '0';
            if(i < s2.size()) sum += s2[s2.size() - 1 - i] - '0';
            ans[ans.size() - 1 - i] = sum % 10 + '0';
            carry = sum / 10;
        }
        
        // Remove leading zeros
        size_t nonZeroPos = ans.find_first_not_of('0');
        if(nonZeroPos == string::npos) ans = "0";
        else ans = ans.substr(nonZeroPos);
        
        if(ans.size() > 80) cout << "overflow\n";
        else cout << ans << '\n';
    }
    
    return 0;
}
