#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n;
    cin >> n;
    
    vector<vector<int>> dices(n, vector<int>(6));
    for(auto &dice : dices){
        for(auto &face : dice) cin >> face;
        sort(dice.begin(), dice.end());
    }
    
    sort(dices.begin(), dices.end());
    
    for(int i = 1; i < n; ++i){
        if(dices[i] == dices[i-1]){
            cout << "No\n";
            return 0;
        }
    }
    
    cout << "Yes\n";
    return 0;
}
