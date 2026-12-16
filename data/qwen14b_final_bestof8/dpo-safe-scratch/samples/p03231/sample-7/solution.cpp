#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n,m;
    cin >> n >> m;
    string s,t;
    cin >> s >> t;
    int lcm = n * m / __gcd(n, m);
    vector<vector<int>> pos1(lcm), pos2(lcm);
    for(int i=0;i<lcm;i++){
        pos1[i] = (i * n / lcm) % n;
        pos2[i] = (i * m / lcm) % m;
    }
    vector<int> count1(26, 0), count2(26, 0);
    for(auto &c: s) count1[c - 'a']++;
    for(auto &c: t) count2[c - 'a']++;
    bool flag = true;
    for(int i=0;i<26;i++){
        if(count1[i] * lcm / n != count2[i] * lcm / m){
            flag = false;
            break;
        }
    }
    if(!flag){
        cout << -1 << endl;
        return 0;
    }
    vector<int> ans;
    for(int i=0;i<lcm;i++){
        if(count1[s[pos1[i]] - 'a'] * lcm / n > 0){
            ans.push_back(s[pos1[i]]);
            count1[s[pos1[i]] - 'a']--;
        }
    }
    for(int i=0;i<lcm;i++){
        if(count2[t[pos2[i]] - 'a'] * lcm / m > 0){
            ans.push_back(t[pos2[i]]);
            count2[t[pos2[i]] - 'a']--;
        }
    }
    for(int i=0;i<lcm;i++){
        if(ans[i] != ans[(i + n) % lcm]){
            cout << -1 << endl;
            return 0;
        }
    }
    cout << lcm << endl;
    return 0;
}
