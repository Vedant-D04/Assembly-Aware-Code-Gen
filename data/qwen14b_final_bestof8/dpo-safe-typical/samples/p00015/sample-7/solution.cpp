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
    ios::sync_with_stdio(false); cin.tie(0);
    int n;
    cin >> n;
    while(n--){
        string s1, s2;
        cin >> s1 >> s2;
        
        int len1 = s1.size();
        int len2 = s2.size();
        int maxi = (len1 > len2) ? len1 : len2;
        
        string ans;
        ans.reserve(maxi + 1);
        int carry = 0;
        
        for(int i=0; i<maxi; ++i){
            int sum = carry;
            if(i < len1) sum += s1[len1 - 1 - i] - '0';
            if(i < len2) sum += s2[len2 - 1 - i] - '0';
            ans.push_back(sum % 10 + '0');
            carry = sum / 10;
        }
        if(carry != 0) ans.push_back(carry + '0');
        
        reverse(ans.begin(), ans.end());
        if(ans.size() <= 80) cout << ans << '\n';
        else cout << "overflow" << '\n';
    }
    
    return 0;
}
