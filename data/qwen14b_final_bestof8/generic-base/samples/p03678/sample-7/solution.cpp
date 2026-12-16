#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    long long l, r;
    cin >> s >> l >> r;
    int n = s.size();
    string t = s + s;
    vector<int> cnt(26);
    for(int i = 0; i < n; ++i){
        cnt[t[i] - 'a'] += 2;
    }
    for(int i = n; i < 2 * n; ++i){
        if(i >= l && i <= r){
            cnt[t[i] - 'a']++;
        }
    }
    for(int i = 0; i < 26; ++i){
        cout << cnt[i] / 2 << " ";
    }
    return 0;
}
