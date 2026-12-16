#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n;
    cin >> n;
    vector<pair<ll, ll>> participants(n);
    for(int i = 0; i < n; ++i){
        cin >> participants[i].first >> participants[i].second;
        participants[i].first += participants[i].second;
    }
    sort(participants.begin(), participants.end());
    
    ll current_height = 0;
    int result = 0;
    for(int i = 0; i < n; ++i){
        if(current_height <= participants[i].first - participants[i].second){
            current_height += participants[i].second;
            ++result;
        }
    }
    cout << result;
}
