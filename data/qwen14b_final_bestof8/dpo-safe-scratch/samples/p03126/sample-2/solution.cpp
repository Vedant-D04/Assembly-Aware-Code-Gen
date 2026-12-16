#include <bits/stdc++.h>
using namespace std;

int main(){
    int n, m;
    cin >> n >> m;
    vector<set<int>> people(n);
    for(int i = 0; i < n; ++i){
        int k;
        cin >> k;
        for(int j = 0; j < k; ++j){
            int food;
            cin >> food;
            people[i].insert(food);
        }
    }
    
    set<int> common = people[0];
    for(int i = 1; i < n; ++i){
        set<int> temp;
        set_intersection(common.begin(), common.end(),
                          people[i].begin(), people[i].end(),
                          inserter(temp, temp.begin()));
        common = temp;
    }
    
    cout << common.size();
}
