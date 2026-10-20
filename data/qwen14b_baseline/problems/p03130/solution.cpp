#include <iostream>
#include <vector>
#include <unordered_set>

using namespace std;

int main() {
    vector<pair<int, int>> roads(3);
    for (int i = 0; i < 3; ++i) {
        cin >> roads[i].first >> roads[i].second;
    }

    // Check if the graph is Eulerian
    vector<int> degree(5, 0); // Degree of each node (1-based index)
    for (const auto& road : roads) {
        degree[road.first]++;
        degree[road.second]++;
    }

    int odd_degree_count = 0;
    for (int i = 1; i <= 4; ++i) {
        if (degree[i] % 2 != 0) {
            odd_degree_count++;
        }
    }

    // A graph has an Eulerian circuit if and only if every vertex has even degree.
    if (odd_degree_count == 0) {
        cout << "YES" << endl;
    } else {
        cout << "NO" << endl;
    }

    return 0;
}
