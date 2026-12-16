#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<int> T(k);
    for(auto &x : T) cin >> x;

    int total = 1 << k;
    for(int mask = 0; mask < total; ++mask){
        int subset = 0;
        vector<int> elements;
        for(int i = 0; i < k; ++i){
            if(mask & (1 << i)){
                subset |= 1 << T[i];
                elements.push_back(T[i]);
            }
        }
        cout << subset << ": ";
        for(int i = 0; i < elements.size(); ++i){
            cout << elements[i];
            if(i + 1 < elements.size()) cout << ' ';
        }
        cout << '\n';
    }

    return 0;
}
