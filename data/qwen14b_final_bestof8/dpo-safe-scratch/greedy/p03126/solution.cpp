#include <bits/stdc++.h>
using namespace std;

int main(){
    int n,m;
    cin >> n >> m;
    vector<set<int>> likes(n);
    for(int i=0;i<n;i++){
        int k;
        cin >> k;
        for(int j=0;j<k;j++){
            int x;
            cin >> x;
            likes[i].insert(x);
        }
    }
    set<int> common = likes[0];
    for(int i=1;i<n;i++){
        set<int> new_common;
        for(auto &x:common){
            if(likes[i].find(x)!=likes[i].end()){
                new_common.insert(x);
            }
        }
        common = new_common;
    }
    cout << common.size() << endl;
}
