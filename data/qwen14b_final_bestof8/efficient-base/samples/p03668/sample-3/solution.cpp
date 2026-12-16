#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<int> degree(N + 1, 0);
    for(int i = 0; i < N - 1; ++i){
        int x, y;
        cin >> x >> y;
        degree[x]++;
        degree[y]++;
    }

    int leaf_count = 0;
    for(int i = 1; i <= N; ++i){
        if(degree[i] == 1){
            leaf_count++;
        }
    }

    if(leaf_count % 2 == 0){
        cout << "Bob\n";
    } else {
        cout << "Alice\n";
    }

    return 0;
}
