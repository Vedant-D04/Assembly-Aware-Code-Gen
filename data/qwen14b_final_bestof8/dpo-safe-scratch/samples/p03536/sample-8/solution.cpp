#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<pair<int, int>> participants(n);
    for(int i=0;i<n;++i){
        cin >> participants[i].first >> participants[i].second;
    }
    sort(participants.begin(), participants.end());
    long long sum = 0;
    int ans = 0;
    for(auto &p : participants){
        if(sum <= p.first){
            sum += p.second;
            ++ans;
        }
    }
    cout << ans;
}
