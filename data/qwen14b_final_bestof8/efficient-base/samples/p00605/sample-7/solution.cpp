#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, K;
    while(cin >> N >> K){
        if(N == 0 && K == 0) break;
        vector<int> S(K);
        for(int &s : S) cin >> s;
        vector<vector<int>> B(N, vector<int>(K));
        for(auto &v : B)
            for(int &b : v) cin >> b;
        
        vector<int> req(K, 0);
        for(const auto &v : B)
            for(int i = 0; i < K; ++i)
                req[i] += v[i];
        
        sort(S.begin(), S.end());
        sort(req.begin(), req.end());
        
        bool possible = true;
        for(int i = 0; i < K; ++i){
            if(S[i] < req[i]){
                possible = false;
                break;
            }
        }
        
        cout << (possible ? "Yes\n" : "No\n");
    }
}
