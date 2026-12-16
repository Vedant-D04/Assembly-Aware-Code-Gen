#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    string s;
    while(cin >> s && s != "#"){
        int n = s.size();
        int cnt = 0;
        char last = '0';
        for(int i=0;i<n;++i){
            if(s[i] == last){
                ++cnt;
                last = (last == '1' ? '2' : '1');
            }
            else{
                last = s[i];
            }
        }
        cout << cnt << "\n";
    }
}
