#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    vector<long long> a(N);
    for(auto &i: a) cin >> i;
    vector<vector<int>> adj(N);
    vector<int> root(N);
    iota(root.begin(), root.end(), 0);
    function<int(int)> find = [&](int x) {
        return root[x] == x ? x : root[x] = find(root[x]);
    };
    for(int i = 0; i < M; ++i) {
        int x, y;
        cin >> x >> y;
        root[find(x)] = find(y);
    }
    unordered_set<int> s;
    for(int i = 0; i < N; ++i) s.insert(find(i));
    if(s.size() == 1) {
        cout << 0 << endl;
        return 0;
    }
    if(s.size() != M + 1) {
        cout << "Impossible" << endl;
        return 0;
    }
    priority_queue<pair<long long, pair<int, int>>, vector<pair<long long, pair<int, int>>>, greater<>> pq;
    for(int i = 0; i < N; ++i) {
        for(int j = i + 1; j < N; ++j) {
            if(find(i) != find(j)) {
                pq.push({a[i] + a[j], {i, j}});
            }
        }
    }
    long long ans = 0;
    while(!pq.empty()) {
        auto [cost, p] = pq.top();
        pq.pop();
        int u = p.first, v = p.second;
        if(find(u) != find(v)) {
            root[find(u)] = find(v);
            ans += cost;
            --M;
        }
        if(M == 0) break;
    }
    if(M != 0) {
        cout << "Impossible" << endl;
    } else {
        cout << ans << endl;
    }
    return 0;
}
