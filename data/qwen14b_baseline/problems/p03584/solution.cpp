#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N;
    long long K;
    cin >> N >> K;
    
    vector<pair<long long, long long>> items(N);
    for(int i = 0; i < N; ++i){
        cin >> items[i].first >> items[i].second;
    }
    
    // Sort items by utility in descending order
    sort(items.begin(), items.end(), [](const pair<long long, long long>& a, const pair<long long, long long>& b){
        return a.second > b.second;
    });
    
    long long max_utility = 0;
    long long current_or = 0;
    
    for(const auto& item : items){
        if((current_or | item.first) <= K){
            max_utility += item.second;
            current_or |= item.first;
        }
    }
    
    cout << max_utility << "\n";
    
    return 0;
}
