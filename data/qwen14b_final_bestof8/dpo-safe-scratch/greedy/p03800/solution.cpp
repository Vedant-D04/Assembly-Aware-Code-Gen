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
        if(s[i]=='o'){
            if(i==0){
                if(s[n-1]=='o'){
                    ans[i]='S';
                    ans[n-1]='S';
                }
                else{
                    ans[i]='W';
                    ans[n-1]='W';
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
                    ans[i]='W';
                    ans[n-1]='W';
                }
                else{
                    ans[i]='S';
                    ans[n-1]='S';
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
    for(int i=0;i<n;i++){
        if(i==0){
            if((ans[i]==ans[n-1])!=(s[i]=='o')){
                cout << "-1\n";
                return 0;
            }
        }
        else{
            if((ans[i]==ans[i-1])!=(s[i]=='o')){
                cout << "-1\n";
                return 0;
            }
        }
    }
    for(auto &c:ans){
        cout << c;
    }
    cout << "\n";
}
