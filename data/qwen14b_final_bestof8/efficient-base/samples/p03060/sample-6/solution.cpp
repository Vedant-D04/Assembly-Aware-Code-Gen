#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int N;
    cin >> N;
    vector<int> V(N), C(N);
    for(int &v : V) cin >> v;
    for(int &c : C) cin >> c;
    
    int max_diff = INT_MIN;
    for(int mask = 0; mask < (1<<N); ++mask){
        int X = 0, Y = 0;
        for(int i = 0; i < N; ++i){
            if(mask & (1 << i)){
                X += V[i];
                Y += C[i];
            }
        }
        max_diff = max(max_diff, X - Y);
    }
    
    cout << max_diff << '\n';
}
