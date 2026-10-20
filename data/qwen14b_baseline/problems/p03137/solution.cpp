#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    
    vector<int> X(M);
    for (int i = 0; i < M; ++i) {
        cin >> X[i];
    }
    
    sort(X.begin(), X.end());
    
    int min_moves = 0;
    for (int i = 1; i < M; ++i) {
        min_moves += X[i] - X[i - 1] - 1;
    }
    
    cout << min_moves << endl;
    
    return 0;
}
