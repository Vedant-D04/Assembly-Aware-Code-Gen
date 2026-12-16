#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    string s;
    cin >> n >> s;
    vector<char> ans(n);
    for(int i=0;i<n;++i){
        if(s[i]=='o'){
            if(i==0){
                if(s[n-1]=='o'){
                    ans[0]='W';
                    ans[1]='W';
                }
                else{
                    ans[0]='S';
                    ans[1]='W';
                }
            }
            else{
                if(ans[i-1]=='S'){
                    ans[i]='S';
                }
                else{
                    ans[i]='W';
                }
            }
        }
        else{
            if(i==0){
                if(s[n-1]=='o'){
                    ans[0]='S';
                    ans[1]='W';
                }
                else{
                    ans[0]='W';
                    ans[1]='W';
                }
            }
            else{
                if(ans[i-1]=='S'){
                    ans[i]='W';
                }
                else{
                    ans[i]='S';
                }
            }
        }
    }
    for(int i=0;i<n;++i){
        if((ans[i]==ans[(i+1)%n] && s[i]=='o') || (ans[i]!=ans[(i+1)%n] && s[i]=='x')){
            continue;
        }
        else{
            cout << "-1\n";
            return 0;
        }
    }
    for(auto &c:ans){
        cout << c;
    }
    cout << '\n';
}
