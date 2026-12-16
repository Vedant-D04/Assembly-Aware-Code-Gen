#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N, M;
    cin >> N >> M;
    
    int Q;
    cin >> Q;
    
    vector<int> operations(Q);
    for(auto &x:operations)
        cin >> x;
    
    unordered_map<int, int> freq;
    for(auto &x:operations)
        ++freq[x];
    
    bool can_be_equal = true;
    for(auto &p:freq){
        if(p.second % N != 0){
            can_be_equal = false;
            break;
        }
    }
    
    cout << (can_be_equal ? "Yes" : "No") << "\n";
}
