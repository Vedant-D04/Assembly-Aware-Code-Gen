#include <bits/stdc++.h>
using namespace std;

int main(){
    int n, k;
    cin >> n >> k;
    vector<int> T(k);
    for(auto &x : T) cin >> x;
    
    int limit = 1 << k;
    for(int i = 0; i < limit; ++i){
        int sum = 0;
        vector<int> subset;
        for(int j = 0; j < k; ++j){
            if(i & (1 << j)){
                sum |= (1 << T[j]);
                subset.push_back(T[j]);
            }
        }
        cout << sum << ": ";
        for(int j = 0; j < subset.size(); ++j){
            cout << subset[j];
            if(j + 1 < subset.size()) cout << " ";
        }
        cout << "\n";
    }
}
