#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int N;
    cin >> N;
    vector<pair<int, int>> participants(N);
    for(auto &p : participants){
        cin >> p.first >> p.second;
    }
    
    sort(participants.begin(), participants.end(), [](const pair<int, int> &a, const pair<int, int> &b){
        return a.first * b.second < b.first * a.second;
    });
    
    long long height = 0;
    int count = 0;
    for(const auto &p : participants){
        if(height <= p.first){
            height += p.second;
            ++count;
        }
    }
    
    cout << count << '\n';
    return 0;
}
