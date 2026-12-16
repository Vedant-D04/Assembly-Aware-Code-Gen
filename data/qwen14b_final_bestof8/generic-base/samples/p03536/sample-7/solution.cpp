#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<pair<int, int>> participants(n);
    for(auto &p: participants){
        cin >> p.first >> p.second;
    }
    sort(participants.begin(), participants.end());
    long long current_height = 0;
    int count = 0;
    for(auto &[h, p]: participants){
        if(current_height <= h){
            current_height += p;
            count++;
        }
    }
    cout << count;
}
