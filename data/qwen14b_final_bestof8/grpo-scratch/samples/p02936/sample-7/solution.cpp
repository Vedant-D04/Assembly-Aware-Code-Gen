#include <bits/stdc++.h>
using namespace std;

struct Node {
    vector<int> children;
    int enterTime = 0;
    int exitTime = 0;
};

class EulerTour {
public:
    vector<Node> nodes;
    vector<pair<int, int>> tour;
    int currentTime = 0;

    EulerTour(int n) {
        nodes.resize(n + 1);
    }

    void dfs(int node, int parent) {
        nodes[node].enterTime = currentTime++;
        tour.push_back({node, 1});
        for (int child : nodes[node].children) {
            if (child != parent) {
                dfs(child, node);
                tour.push_back({node, 1});
            }
        }
        nodes[node].exitTime = currentTime++;
        tour.push_back({node, 0});
    }

    void addInterval(int startNode, int value) {
        int startTime = nodes[startNode].enterTime;
        int endTime = nodes[startNode].exitTime;
        tour[startTime].second += value;
        tour[endTime].second -= value;
    }

    vector<int> calculate() {
        vector<int> result(nodes.size(), 0);
        int currentValue = 0;
        for (const auto& [node, delta] : tour) {
            currentValue += delta;
            result[node] = currentValue;
        }
        return result;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Q;
    cin >> N >> Q;

    EulerTour et(N);
    for (int i = 0; i < N - 1; ++i) {
        int a, b;
        cin >> a >> b;
        et.nodes[a].children.push_back(b);
        et.nodes[b].children.push_back(a);
    }

    et.dfs(1, -1);

    for (int i = 0; i < Q; ++i) {
        int p, x;
        cin >> p >> x;
        et.addInterval(p, x);
    }

    vector<int> result = et.calculate();

    for (int i = 1; i <= N; ++i) {
        cout << result[i] << (i == N ? '\n' : ' ');
    }

    return 0;
}
