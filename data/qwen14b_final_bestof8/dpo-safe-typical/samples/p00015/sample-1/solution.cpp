#include<bits/stdc++.h>
using namespace std;

#define REP(i,s,n) for(int i=s;i<n;++i)
#define rep(i,n) REP(i,0,n)
#define SORT(c) sort((c).begin(),(c).end())
#define IINF INT_MAX
#define LLINF LLONG_MAX

typedef long long ll;
typedef pair<int, int> ii;

int main(){
    int n;
    cin >> n;
    while(n--){
        string s1, s2;
        cin >> s1 >> s2;
        
        unsigned long long carry = 0;
        int maxSize = max(s1.size(), s2.size());
        string ans(maxSize + 1, '0');
        
        REP(i, 0, maxSize){
            unsigned long long sum = carry;
            if(i < s1.size()) sum += s1[s1.size() - 1 - i] - '0';
            if(i < s2.size()) sum += s2[s2.size() - 1 - i] - '0';
            ans[ans.size() - 1 - i] = '0' + (sum % 10);
            carry = sum / 10;
        }
        if(carry != 0) ans[0] = '0' + carry;
        
        if(ans[0] == '0') ans = ans.substr(1);
        if(ans.size() > 80) cout << "overflow\n";
        else cout << ans << '\n';
    }
    
    return 0;
}
