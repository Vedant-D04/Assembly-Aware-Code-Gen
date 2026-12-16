#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int N, M;
    cin >> N >> M;
    
    vector<int> liked(M + 1, 0);
    
    for(int i = 0; i < N; ++i){
        int K;
        cin >> K;
        vector<int> likes(K);
        for(int j = 0; j < K; ++j){
            cin >> likes[j];
            ++liked[likes[j]];
        }
    }
    
    int count = 0;
    for(int i = 1; i <= M; ++i){
        if(liked[i] == N){
            ++count;
        }
    }
    
    cout << count << '\n';
    return 0;
}
