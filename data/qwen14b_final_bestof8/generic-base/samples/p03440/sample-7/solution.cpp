#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;

    vector<int> values(N);
    for(int &value : values) cin >> value;

    vector<bool> visited(N, false);

    // Union-Find data structure
    vector<int> parent(N);
    for(int i = 0; i < N; ++i) parent[i] = i;

    auto find = [&](int u) -> int {
        return parent[u] == u ? u : (parent[u] = find(parent[u]));
    };

    auto unite = [&](int u, int v) {
        int pu = find(u), pv = find(v);
        if(pu != pv) parent[pu] = pv;
    };

    for(int i = 0; i < M; ++i) {
        int x, y;
        cin >> x >> y;
        unite(x, y);
        visited[x] = true;
        visited[y] = true;
    }

    // Count connected components
    int components = 0;
    for(int i = 0; i < N; ++i) {
        if(!visited[i]) {
            visited[i] = true;
            components++;
        }
    }

    // If more than one component, we need to connect them
    if(components > 1) {
        // Select the two smallest unconnected vertices to connect
        vector<int> smallest_values;
        for(int i = 0; i < N; ++i) {
            if(!visited[i]) {
                smallest_values.push_back(values[i]);
                visited[i] = true;
            }
        }

        if(smallest_values.size() < 2) {
            cout << "Impossible" << endl;
        } else {
            sort(begin(smallest_values), end(smallest_values));
            cout << smallest_values[0] + smallest_values[1] << endl;
        }
    } else {
        cout << 0 << endl;
    }

    return 0;
}
