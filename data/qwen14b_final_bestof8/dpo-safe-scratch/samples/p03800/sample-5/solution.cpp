#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n;
    cin >> n;
    string s;
    cin >> s;
    
    // Check for the possibility of having a valid configuration
    for(int i=0;i<n;++i){
        if(s[i]==s[(i+1)%n] && s[i]==s[(i+n-1)%n]){
            cout << "-1\n";
            return 0;
        }
    }
    
    // Assign the first animal as a sheep
    string ans(n,'S');
    
    // Assign the rest based on the responses
    for(int i=1;i<n;++i){
        if(s[i-1]=='o'){
            ans[i]=ans[i-1];
        }else{
            ans[i]=(ans[i-1]=='S'?'W':'S');
        }
    }
    
    // Check the last and first animal's response to ensure consistency
    if(s[n-1]=='o'){
        if(ans[0]!=ans[n-1]){
            cout << "-1\n";
            return 0;
        }
    }else{
        if(ans[0]==ans[n-1]){
            cout << "-1\n";
            return 0;
        }
    }
    
    cout << ans << "\n";
}
