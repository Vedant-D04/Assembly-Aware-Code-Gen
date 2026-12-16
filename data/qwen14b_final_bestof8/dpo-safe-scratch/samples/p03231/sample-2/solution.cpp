#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n,m;
    cin >> n >> m;
    string s,t;
    cin >> s >> t;
    int l = lcm(n,m);
    vector<int> pos_s(l/n), pos_t(l/m);
    for(int i=0;i<n;i++){
        pos_s[i] = i*(l/n);
    }
    for(int i=0;i<m;i++){
        pos_t[i] = i*(l/m);
    }
    vector<char> str(l);
    bool flag = true;
    for(int i=0;i<l;i++){
        char c_s = ' ', c_t = ' ';
        for(int j=0;j<n;j++){
            if(pos_s[j] == i){
                c_s = s[j];
                break;
            }
        }
        for(int j=0;j<m;j++){
            if(pos_t[j] == i){
                c_t = t[j];
                break;
            }
        }
        if(c_s != ' ' && c_t != ' ' && c_s != c_t){
            flag = false;
            break;
        }
        str[i] = (c_s != ' ') ? c_s : c_t;
    }
    if(!flag){
        cout << "-1\n";
    }else{
        cout << l << "\n";
    }
}
