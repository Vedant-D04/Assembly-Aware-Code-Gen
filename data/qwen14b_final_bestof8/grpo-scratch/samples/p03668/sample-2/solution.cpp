#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

// Function to calculate the mex of a set of numbers
int mex(const vector<int>& nums) {
    unordered_map<int, bool> seen;
    for (int num : nums) {
        seen[num] = true;
    }
    int mex = 0;
    while (seen[mex]) {
        mex++;
    }
    return mex;
}

// Depth-first search to calculate Grundy numbers
int dfs(int node, int parent, const vector<vector<int>>& tree, vector<int>& grundy) {
    vector<int> child_grundies;
    for (int neighbor : tree[node]) {
        if (neighbor != parent) {
            child_grundies.push_back(dfs(neighbor, node, tree, grundy));
        }
    }
    grundy[node] = mex(child_grundies) + 1;
    return grundy[node];
}

int main() {
    int N;
    cin >> N;
    
    vector<vector<int>> tree(N + 1);
    for (int i = 0; i < N - 1; ++i) {
        int x, y;
        cin >> x >> y;
        tree[x].push_back(y);
        tree[y].push_back(x);
    }
    
    vector<int> grundy(N + 1, 0);
    dfs(1, -1, tree, grundy);
    
    if (grundy[1] > 0) {
        cout << "Alice" << endl;
    } else {
        cout << "Bob" << endl;
    }
    
    return 0;
}
