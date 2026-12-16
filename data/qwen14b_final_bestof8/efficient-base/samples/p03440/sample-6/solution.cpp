#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    vector<int> a(N);
    for(int &v : a){
        cin >> v;
    }

    vector<vector<int>> adj(N);
    for(int i = 0; i < M; ++i){
        int x, y;
        cin >> x >> y;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }

    vector<bool> visited(N, false);
    vector<int> min_cost(N, INT_MAX);

    auto dfs = [&](auto &&dfs, int node, int parent) -> void {
        visited[node] = true;
        for(int neighbor : adj[node]){
            if(neighbor != parent){
                dfs(dfs, neighbor, node);
                min_cost[node] = min(min_cost[node], min_cost[neighbor]);
            }
        }
    };

    // Find the connected components
    int components = 0;
    for(int i = 0; i < N; ++i){
        if(!visited[i]){
            components++;
            min_cost[i] = a[i];
            dfs(dfs, i, -1);
        }
    }

    if(components == 1){
        cout << "0\n";
        return 0;
    }

    // Kruskal's algorithm to find the minimum spanning tree
    vector<pair<int, pair<int, int>>> edges;
    for(int i = 0; i < N; ++i){
        for(int j : adj[i]){
            if(i < j){
                edges.emplace_back(a[i] + a[j], make_pair(i, j));
            }
        }
    }

    sort(edges.begin(), edges.end());

    vector<int> root(N);
    for(int i = 0; i < N; ++i){
        root[i] = i;
    }

    auto find = [&](auto &&find, int i) -> int {
        if(root[i] != i){
            root[i] = find(find, root[i]);
        }
        return root[i];
    };

    long long total_cost = 0;
    int added_edges = 0;

    for(auto &edge : edges){
        int weight = edge.first;
        int u = edge.second.first;
        int v = edge.second.second;

        int root_u = find(find, u);
        int root_v = find(find, v);

        if(root_u != root_v){
            root[root_u] = root_v;
            total_cost += weight;
            added_edges++;

            if(added_edges == N - components){
                break;
            }
        }
    }

    if(added_edges == N - components){
        cout << total_cost << "\n";
    } else {
        cout << "Impossible\n";
    }

    return 0;
}
