#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N;
    cin >> N;
    
    vector<pair<int, int>> participants(N);
    for(auto &p : participants) {
        cin >> p.first >> p.second;
    }
    
    sort(participants.begin(), participants.end());
    
    long long stack_height = 0;
    int count = 0;
    
    for(const auto &p : participants) {
        if(stack_height <= p.first) {
            stack_height += p.second;
            ++count;
        }
    }
    
    cout << count << '\n';
    
    return 0;
}
