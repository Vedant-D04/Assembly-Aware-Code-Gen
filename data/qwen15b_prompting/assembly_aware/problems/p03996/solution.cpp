#include <iostream>
#include <vector>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    
    vector<vector<int>> arr(N);
    for (int i = 0; i < N; ++i) {
        arr[i].resize(M);
        for (int j = 0; j < M; ++j) {
            arr[i][j] = j + 1;
        }
    }
    
    int Q;
    cin >> Q;
    
    vector<int> ops(Q);
    for (int i = 0; i < Q; ++i) {
        cin >> ops[i];
    }
    
    bool possible = true;
    for (int i = 0; i < Q; ++i) {
        int idx = ops[i] - 1;
        for (int j = 0; j < M; ++j) {
            if (arr[idx][j] != j + 1) {
                possible = false;
                break;
            }
        }
        if (!possible) {
            break;
        }
    }
    
    cout << (possible ? "Yes" : "No") << endl;
    
    return 0;
}
