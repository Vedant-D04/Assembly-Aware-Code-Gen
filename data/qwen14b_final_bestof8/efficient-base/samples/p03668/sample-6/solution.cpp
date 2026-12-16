#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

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
    for(int i = 2; i <= n; ++i){
        if(degree[i] == 1){
            leaf_count++;
        }
    }

    if(leaf_count % 2 == 1){
        cout << "Alice\n";
    } else {
        cout << "Bob\n";
    }

    return 0;
}
