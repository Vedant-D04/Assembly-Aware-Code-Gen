#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n,m;
    cin >> n >> m;
    vector<int> seq(n);
    for(int i = 0; i < n; ++i){
        seq[i] = i+1;
    }
    unordered_map<int,int> pos;
    for(int i = 0; i < n; ++i){
        pos[seq[i]] = i;
    }
    for(int i = 0; i < m; ++i){
        int e;
        cin >> e;
        int p = pos[e];
        pos[e] = 0;
        for(auto &kv : pos){
            if(kv.second < p)
                kv.second++;
        }
        seq.erase(seq.begin()+p);
        seq.insert(seq.begin(),e);
    }
    for(int i = 0; i < n; ++i){
        cout << seq[i] << "\n";
    }
}
