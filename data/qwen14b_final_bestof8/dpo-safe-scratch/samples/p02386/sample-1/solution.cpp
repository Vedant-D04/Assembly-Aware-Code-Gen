#include <bits/stdc++.h>
using namespace std;

int main(){
    int n;
    cin >> n;
    vector<vector<int>> dices(n, vector<int>(6));
    for(auto &dice : dices){
        for(int &face : dice) cin >> face;
        sort(dice.begin(), dice.end());
        rotate(dice.begin(), min_element(dice.begin(), dice.end()), dice.end());
    }
    sort(dices.begin(), dices.end());
    auto it = unique(dices.begin(), dices.end());
    cout << (it == dices.end() ? "Yes" : "No") << endl;
}
