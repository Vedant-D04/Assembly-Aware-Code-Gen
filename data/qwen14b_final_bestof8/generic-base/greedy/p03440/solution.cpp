#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    
    vector<int> values(N);
    for (int i = 0; i < N; ++i) {
        cin >> values[i];
    }
    
    vector<bool> visited(N, false);
    vector<pair<int, int>> edges(M);
    for (int i = 0; i < M; ++i) {
        cin >> edges[i].first >> edges[i].second;
        visited[edges[i].first] = true;
        visited[edges[i].second] = true;
    }
    
    int components = 0;
    for (bool v : visited) {
        if (!v) ++components;
    }
    
    if (components <= 1) {
        cout << "0\n";
        return 0;
    }
    
    if (M >= N - 1) {
        cout << "Impossible\n";
        return 0;
    }
    
    sort(values.begin(), values.end());
    
    long long cost = 0;
    for (int i = 0; i < components - 1; ++i) {
        cost += values[i];
    }
    
    cout << cost << "\n";
    return 0;
}
