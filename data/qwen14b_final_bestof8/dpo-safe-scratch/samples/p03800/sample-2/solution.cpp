#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    string s;
    cin >> s;
    vector<char> ans(n,' ');
    bool ok = true;
    for(int i=0;i<n && ok;++i){
        if(ans[i]==' '){
            ans[i]='S';
            if(s[i]=='o'){
                if(ans[(i-1+n)%n]==' '){
                    ans[(i-1+n)%n]='S';
                }
                else if(ans[(i-1+n)%n]!='S'){
                    ok = false;
                }
                if(ans[(i+1)%n]==' '){
                    ans[(i+1)%n]='S';
                }
                else if(ans[(i+1)%n]!='S'){
                    ok = false;
                }
            }
            else{
                if(ans[(i-1+n)%n]==' '){
                    ans[(i-1+n)%n]='W';
                }
                else if(ans[(i-1+n)%n]!='W'){
                    ok = false;
                }
                if(ans[(i+1)%n]==' '){
                    ans[(i+1)%n]='W';
                }
                else if(ans[(i+1)%n]!='W'){
                    ok = false;
                }
            }
        }
    }
    for(int i=0;i<n;++i){
        if(ans[i]==' '){
            if(s[i]=='o'){
                ans[i]='S';
                if(ans[(i+1)%n]==' '){
                    ans[(i+1)%n]='S';
                }
                else if(ans[(i+1)%n]!='S'){
                    ok = false;
                }
            }
            else{
                ans[i]='W';
                if(ans[(i+1)%n]==' '){
                    ans[(i+1)%n]='W';
                }
                else if(ans[(i+1)%n]!='W'){
                    ok = false;
                }
            }
        }
    }
    if(ok){
        for(auto &c:ans){
            cout << c;
        }
        cout << "\n";
    }
    else{
        cout << "-1\n";
    }
}
