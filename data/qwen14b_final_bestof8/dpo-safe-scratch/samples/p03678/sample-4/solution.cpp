#include <bits/stdc++.h>
using namespace std;

int main(){
    string s;
    long long l, r;
    cin >> s >> l >> r;
    int len = s.size();
    int cnt[26] = {0};
    for(int i=0; i<len; i++){
        cnt[s[i]-'a']++;
    }
    if(r<=len){
        for(long long i=l-1; i<r; i++){
            cout << cnt[s[i]-'a'] << " ";
        }
        return 0;
    }
    long long full = (r-l+1)/(2*len);
    long long rem = (r-l+1)%(2*len);
    for(int i=0; i<26; i++){
        cnt[i]*=full;
    }
    for(int i=0; i<rem; i++){
        cnt[s[i]-'a']++;
    }
    for(int i=0; i<26; i++){
        cout << cnt[i] << " ";
    }
}
