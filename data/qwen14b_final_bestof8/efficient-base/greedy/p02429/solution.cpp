#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<int> T(k);
    for(int &x : T) cin >> x;

    int total_subsets = 1 << k;
    for(int mask = 0; mask < total_subsets; ++mask){
        int subset_sum = 0;
        vector<int> subset_elements;
        for(int i = 0; i < k; ++i){
            if(mask & (1 << i)){
                subset_sum |= (1 << T[i]);
                subset_elements.push_back(T[i]);
            }
        }
        cout << subset_sum << ":";
        for(size_t i = 0; i < subset_elements.size(); ++i){
            if(i > 0) cout << " ";
            cout << subset_elements[i];
        }
        cout << "\n";
    }

    return 0;
}
