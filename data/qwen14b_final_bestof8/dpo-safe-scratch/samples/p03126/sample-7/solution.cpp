#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n,m;
    cin >> n >> m;
    vector<unordered_set<int>> people(n);
    for(int i=0;i<n;i++){
        int k;
        cin >> k;
        for(int j=0;j<k;j++){
            int x;
            cin >> x;
            people[i].insert(x);
        }
    }
    unordered_set<int> common = people[0];
    for(int i=1;i<n;i++){
        unordered_set<int> new_common;
        for(auto &x:common){
            if(people[i].count(x)){
                new_common.insert(x);
            }
        }
        common = new_common;
    }
    cout << common.size() << "\n";
}
