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
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    cin >> n;
    while(n--){
        string s1, s2;
        cin >> s1 >> s2;
        
        int carry = 0;
        int maxi = max(s1.size(), s2.size());
        string ans = "";
        ans.reserve(maxi + 1); // Reserve space for the result
        
        for(int i = 0; i < maxi; ++i){
            int sum = carry;
            if(i < s1.size()) sum += s1[s1.size() - 1 - i] - '0';
            if(i < s2.size()) sum += s2[s2.size() - 1 - i] - '0';
            ans += '0' + sum % 10;
            carry = sum / 10;
        }
        if(carry) ans += '0' + carry;
        
        reverse(ans.begin(), ans.end());
        if(ans.size() <= 80) cout << ans << '\n';
        else cout << "overflow" << '\n';
    }
    
    return 0;
}
