#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    string s;
    cin >> s;
    int n = s.size();
    int maxlen = 0;
    for(int i = 0; i < n; ++i){
        int len = 0;
        for(int j = i; j < n; ++j){
            if(s[j] == 'A' || s[j] == 'C' || s[j] == 'G' || s[j] == 'T'){
                len++;
                maxlen = max(maxlen, len);
            }
            else{
                break;
            }
        }
    }
    cout << maxlen << '\n';
    return 0;
}
