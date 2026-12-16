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
    
    for (int i = 0; i < Q; ++i) {
        int a;
        cin >> a;
        
        // Move the element at index 'a' to the front of the array
        for (int j = a - 1; j > 0; --j) {
            swap(arr[j], arr[j - 1]);
        }
    }
    
    // Check if all arrays are identical
    bool allEqual = true;
    for (int i = 0; i < N; ++i) {
        if (!arr[i].empty()) {
            if (arr[i] != arr[0]) {
                allEqual = false;
                break;
            }
        }
    }
    
    if (allEqual) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }
    
    return 0;
}
