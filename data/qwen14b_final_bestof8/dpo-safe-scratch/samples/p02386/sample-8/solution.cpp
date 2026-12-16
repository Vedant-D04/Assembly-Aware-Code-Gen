#include <bits/stdc++.h>
using namespace std;

int main(){
    int n;
    cin >> n;
    vector<vector<int>> dice(n, vector<int>(6));
    for(auto &d : dice){
        for(auto &x : d){
            cin >> x;
        }
    }

    auto rotate = [&](vector<int> v, int k) -> vector<int> {
        vector<int> res(v.size());
        for(int i=0;i<v.size();i++){
            res[(i+k)%v.size()] = v[i];
        }
        return res;
    };

    for(int i=0;i<n;i++){
        sort(dice[i].begin(), dice[i].end());
        for(int j=0;j<4;j++){
            dice[i] = rotate(dice[i], 1);
            sort(dice[i].begin(), dice[i].end());
        }
    }

    sort(dice.begin(), dice.end());

    bool flag = true;
    for(int i=0;i<n-1;i++){
        if(dice[i] == dice[i+1]){
            flag = false;
            break;
        }
    }

    if(flag){
        cout << "Yes";
    }else{
        cout << "No";
    }

}
