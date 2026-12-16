#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    string s;
    cin >> s;
    vector<char> ans(n);
    for(int i=0;i<n;i++){
        if(i==0){
            if(s[i]=='o'){
                ans[i]='S';
                ans[i+1]='S';
            }
            else{
                ans[i]='W';
                ans[i+1]='S';
            }
        }
        else{
            if(s[i]=='o'){
                if(ans[i-1]==ans[i]){
                    ans[i+1]=ans[i];
                }
                else{
                    ans[i+1]=(ans[i-1]=='S'?'W':'S');
                }
            }
            else{
                if(ans[i-1]==ans[i]){
                    ans[i+1]=(ans[i-1]=='S'?'W':'S');
                }
                else{
                    ans[i+1]=ans[i];
                }
            }
        }
    }
    if(ans[n-1]!=ans[0] && s[n-1]=='o'){
        cout << -1 << endl;
        return 0;
    }
    if(ans[n-1]==ans[0] && s[n-1]=='x'){
        cout << -1 << endl;
        return 0;
    }
    for(auto c:ans){
        cout << c;
    }
    cout << endl;
}
