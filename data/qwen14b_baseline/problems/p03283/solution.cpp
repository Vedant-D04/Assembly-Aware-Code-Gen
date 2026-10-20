#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N, M, Q;
    cin >> N >> M >> Q;
    
    vector<pair<int, int>> trains(M);
    for(int i = 0; i < M; ++i){
        cin >> trains[i].first >> trains[i].second;
    }
    
    vector<pair<int, int>> queries(Q);
    for(int i = 0; i < Q; ++i){
        cin >> queries[i].first >> queries[i].second;
    }
    
    vector<vector<int>> train_positions(N + 1);
    for(int i = 0; i < M; ++i){
        train_positions[trains[i].first].push_back(i);
        if(trains[i].second < N){
            train_positions[trains[i].second + 1].push_back(-i - 1);
        }
    }
    
    vector<int> cumulative_train_count(N + 1, 0);
    for(int i = 1; i <= N; ++i){
        cumulative_train_count[i] = cumulative_train_count[i - 1];
        for(int train_index : train_positions[i]){
            if(train_index >= 0){
                cumulative_train_count[i]++;
            } else {
                cumulative_train_count[i]--;
            }
        }
    }
    
    for(const auto& query : queries){
        int p = query.first;
        int q = query.second;
        cout << cumulative_train_count[q] - cumulative_train_count[p - 1] << "\n";
    }
    
    return 0;
}
