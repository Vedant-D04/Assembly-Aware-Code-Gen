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
        
        int carry = 0;
        int maxi = max(s1.size(), s2.size());
        string ans = "";
        ans.reserve(maxi + 1); // Preallocate memory to avoid reallocations
        
        for(int i = 0; i < maxi; i += 4){
            int sum[4] = {carry, carry, carry, carry};
            bool s1Valid = i < s1.size();
            bool s2Valid = i < s2.size();
            
            if(s1Valid) sum[0] += (int)(s1[s1.size() - 1 - i] - '0');
            if(s2Valid) sum[0] += (int)(s2[s2.size() - 1 - i] - '0');
            if(s1Valid && i+1 < s1.size()) sum[1] += (int)(s1[s1.size() - 2 - i] - '0');
            if(s2Valid && i+1 < s2.size()) sum[1] += (int)(s2[s2.size() - 2 - i] - '0');
            if(s1Valid && i+2 < s1.size()) sum[2] += (int)(s1[s2.size() - 3 - i] - '0');
            if(s2Valid && i+2 < s2.size()) sum[2] += (int)(s2[s2.size() - 3 - i] - '0');
            if(s1Valid && i+3 < s1.size()) sum[3] += (int)(s2[s1.size() - 4 - i] - '0');
            if(s2Valid && i+3 < s2.size()) sum[3] += (int)(s2[s2.size() - 4 - i] - '0');
            
            for(int j = 0; j < 4 && i+j < maxi; ++j){
                ans += ('0' + sum[j] % 10);
                carry = sum[j] / 10;
            }
        }
        
        if(carry != 0) ans += ('0' + carry);
        
        if(ans.size() <= 80) cout << ans << '\n';
        else cout << "overflow" << '\n';
    }
    
    return 0;
}
