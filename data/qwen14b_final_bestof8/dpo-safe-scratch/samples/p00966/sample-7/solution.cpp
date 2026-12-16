#include <bits/stdc++.h>
using namespace std;

// Function to perform DFS to determine the characters at specified positions
void dfs(int pos, vector<vector<int>>& graph, vector<char>& chars, vector<bool>& visited) {
    visited[pos] = true;
    for (int next : graph[pos]) {
        if (!visited[next]) {
            chars[next] = chars[pos];
            dfs(next, graph, chars, visited);
        }
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, a, b, q;
    cin >> n >> a >> b >> q;

    vector<pair<int, char>> fixed_positions(a);
    for (int i = 0; i < a; ++i)
        cin >> fixed_positions[i].first >> fixed_positions[i].second;

    vector<pair<int, int>> duplicate_substrings(b);
    for (int i = 0; i < b; ++i)
        cin >> duplicate_substrings[i].first >> duplicate_substrings[i].second;

    vector<int> queries(q);
    for (int& query : queries)
        cin >> query;

    // Initialize a graph to represent the connections between positions
    vector<vector<int>> graph(n + 1);
    for (const auto& ds : duplicate_substrings) {
        int start1 = ds.first;
        int length = ds.second != 0 ? ds.first - ds.second : n + 1 - ds.first;
        for (int offset = 0; offset < length; ++offset) {
            graph[start1 + offset].push_back(ds.second + offset);
            graph[ds.second + offset].push_back(start1 + offset);
        }
    }

    // Initialize the characters array with '?'
    vector<char> chars(n + 1, '?');

    // Set the fixed positions
    for (const auto& fp : fixed_positions)
        chars[fp.first] = fp.second;

    // Perform DFS to propagate the fixed characters to connected positions
    vector<bool> visited(n + 1, false);
    for (int i = 1; i <= n; ++i) {
        if (chars[i] != '?' && !visited[i])
            dfs(i, graph, chars, visited);
    }

    // Output the characters at the queried positions
    for (int query : queries)
        cout << chars[query];
    cout << '\n';

    return 0;
}
