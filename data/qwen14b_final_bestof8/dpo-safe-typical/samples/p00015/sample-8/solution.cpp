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
        vector<char> ans;
        ans.reserve(max(s1.size(), s2.size()) + 1);
        
        int i1 = s1.size() - 1;
        int i2 = s2.size() - 1;
        
        while(i1 >= 0 || i2 >= 0 || carry > 0){
            int sum = carry;
            if(i1 >= 0) sum += s1[i1--] - '0';
            if(i2 >= 0) sum += s2[i2--] - '0';
            ans.push_back(sum % 10 + '0');
            carry = sum / 10;
        }
        
        if(ans.size() > 80){
            cout << "overflow" << '\n';
        } else {
            reverse(ans.begin(), ans.end());
            cout << string(ans.begin(), ans.end()) << '\n';
        }
    }
    
    return 0;
}
