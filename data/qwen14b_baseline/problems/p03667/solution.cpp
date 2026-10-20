#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N, M;
    cin >> N >> M;
    
    vector<int> A(N);
    for(int &x : A) cin >> x;
    
    vector<pair<int, int>> changes(M);
    for(auto &p : changes) cin >> p.first >> p.second;
    
    auto solve = [&](const vector<int>& B){
        vector<int> freq(N+1, 0);
        for(int x : B) freq[x]++;
        
        int ans = 0;
        for(int i = 1; i <= N; ++i){
            if(freq[i] > 0){
                int need = freq[i];
                while(need > 0){
                    if(need <= freq[need]){
                        freq[need] -= need;
                        need = 0;
                    } else {
                        ans += need - freq[need];
                        freq[need] = 0;
                        need = need - freq[need];
                    }
                }
            }
        }
        return ans;
    };
    
    vector<int> B = A;
    for(int j = 0; j < M; ++j){
        B[changes[j].first-1] = changes[j].second;
        cout << solve(B) << "\n";
    }
    
    return 0;
}
