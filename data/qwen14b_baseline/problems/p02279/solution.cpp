#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct Node {
    int parent;
    int depth;
    string type;
    vector<int> children;
};

int main() {
    int n;
    cin >> n;
    
    vector<Node> nodes(n);
    vector<vector<int>> adjacencyList(n);
    
    // Read input and build the tree
    for (int i = 0; i < n; ++i) {
        int id, k;
        cin >> id >> k;
        nodes[id].children.resize(k);
        for (int j = 0; j < k; ++j) {
            cin >> nodes[id].children[j];
            adjacencyList[id].push_back(nodes[id].children[j]);
        }
    }
    
    // BFS to determine depths and parents
    vector<bool> visited(n, false);
    vector<int> queue;
    queue.push_back(0); // Assuming node 0 is the root
    visited[0] = true;
    nodes[0].depth = 0;
    nodes[0].parent = -1;
    
    while (!queue.empty()) {
        int current = queue.front();
        queue.erase(queue.begin());
        
        for (int child : adjacencyList[current]) {
            if (!visited[child]) {
                visited[child] = true;
                nodes[child].parent = current;
                nodes[child].depth = nodes[current].depth + 1;
                queue.push_back(child);
            }
        }
    }
    
    // Determine node types
    for (int i = 0; i < n; ++i) {
        if (nodes[i].children.empty()) {
            nodes[i].type = "leaf";
        } else if (nodes[i].parent == -1) {
            nodes[i].type = "root";
        } else {
            nodes[i].type = "internal node";
        }
    }
    
    // Output the results
    for (int i = 0; i < n; ++i) {
        cout << "node " << i << ": parent = " << nodes[i].parent 
             << ", depth = " << nodes[i].depth << ", " << nodes[i].type 
             << ", [" << (nodes[i].children.empty() ? "" : "");
        for (size_t j = 0; j < nodes[i].children.size(); ++j) {
            cout << nodes[i].children[j];
            if (j != nodes[i].children.size() - 1) {
                cout << ", ";
            }
        }
        cout << "]" << endl;
    }
    
    return 0;
}
