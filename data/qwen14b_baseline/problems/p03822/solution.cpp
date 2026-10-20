#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    
    vector<int> a(N + 1);
    for (int i = 2; i <= N; ++i) {
        cin >> a[i];
    }
    
    vector<int> indegree(N + 1, 0);
    for (int i = 2; i <= N; ++i) {
        indegree[a[i]]++;
    }
    
    queue<int> q;
    for (int i = 1; i <= N; ++i) {
        if (indegree[i] == 0) {
            q.push(i);
        }
    }
    
    int depth = 0;
    while (!q.empty()) {
        int size = q.size();
        for (int i = 0; i < size; ++i) {
            int u = q.front();
            q.pop();
            indegree[u]--;
            if (u != 1 && indegree[a[u]] == 0) {
                q.push(a[u]);
            }
        }
        depth++;
    }
    
    cout << depth - 1 << endl;
    return 0;
}
