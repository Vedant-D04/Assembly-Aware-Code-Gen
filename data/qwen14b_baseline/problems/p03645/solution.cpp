#include <iostream>
#include <vector>
#include <unordered_set>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;

    vector<unordered_set<int>> graph(N + 1);

    for (int i = 0; i < M; ++i) {
        int a, b;
        cin >> a >> b;
        graph[a].insert(b);
        graph[b].insert(a);
    }

    unordered_set<int> reachable_from_1;
    for (int neighbor : graph[1]) {
        reachable_from_1.insert(neighbor);
    }

    bool possible = false;
    for (int island : reachable_from_1) {
        if (graph[island].find(N) != graph[island].end()) {
            possible = true;
            break;
        }
    }

    if (possible) {
        cout << "POSSIBLE" << endl;
    } else {
        cout << "IMPOSSIBLE" << endl;
    }

    return 0;
}
