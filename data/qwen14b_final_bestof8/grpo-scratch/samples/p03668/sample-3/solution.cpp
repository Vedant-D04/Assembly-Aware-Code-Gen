#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n;
    cin >> n;
    
    vector<int> degree(n + 1, 0);
    for(int i = 0; i < n - 1; ++i){
        int x, y;
        cin >> x >> y;
        degree[x]++;
        degree[y]++;
    }
    
    int leaf_count = 0;
    for(int i = 1; i <= n; ++i){
        if(degree[i] == 1){
            leaf_count++;
        }
    }
    
    // In a tree, the number of leaves is always even except when the tree is a single edge (which is not possible here as n >= 2)
    // If the number of leaves is odd, then Bob will win, otherwise Alice will win.
    if(leaf_count % 2 == 0){
        cout << "Alice\n";
    } else {
        cout << "Bob\n";
    }
    
    return 0;
}
