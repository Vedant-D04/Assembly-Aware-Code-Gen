#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M, Q;
    cin >> N >> M >> Q;
    vector<int> operations(Q);
    for(int &op : operations){
        cin >> op;
    }

    // Count occurrences of each operation
    vector<int> count(M + 1, 0);
    for(int op : operations){
        count[op]++;
    }

    // Check if all counts are multiples of N
    for(int c : count){
        if(c % N != 0){
            cout << "No\n";
            return 0;
        }
    }

    cout << "Yes\n";
    return 0;
}
