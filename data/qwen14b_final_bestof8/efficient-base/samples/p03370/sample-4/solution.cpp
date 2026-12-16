#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, X;
    cin >> N >> X;

    vector<int> m(N);
    for(auto &x : m) cin >> x;

    int total = accumulate(m.begin(), m.end(), 0);
    int remaining = X - total;
    int max_doughnuts = N;

    priority_queue<int, vector<int>, greater<int>> pq(m.begin(), m.end());

    while(remaining >= pq.top()){
        remaining -= pq.top();
        pq.pop();
        max_doughnuts++;
    }

    cout << max_doughnuts << '\n';
}
