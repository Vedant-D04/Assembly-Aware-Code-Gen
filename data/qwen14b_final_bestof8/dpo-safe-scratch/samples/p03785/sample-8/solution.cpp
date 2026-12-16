#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int N, C, K;
    cin >> N >> C >> K;
    
    vector<int> T(N);
    for(int i = 0; i < N; ++i) {
        cin >> T[i];
    }
    
    sort(T.begin(), T.end());
    
    priority_queue<long long, vector<long long>, greater<long long>> pq;
    
    for(int i = 0; i < N; ++i) {
        if(pq.empty() || pq.top() < T[i]) {
            // Start a new bus
            pq.push(T[i] + K);
        } else {
            // Use the existing bus
            pq.pop();
            pq.push(pq.top() + K);
        }
    }
    
    cout << pq.size() << "\n";
    
    return 0;
}
