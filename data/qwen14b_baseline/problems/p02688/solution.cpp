#include <iostream>
#include <vector>
using namespace std;

int main() {
    int N, K;
    cin >> N >> K;
    
    vector<bool> hasSnack(N + 1, false);
    
    for (int i = 0; i < K; ++i) {
        int d;
        cin >> d;
        for (int j = 0; j < d; ++j) {
            int A;
            cin >> A;
            hasSnack[A] = true;
        }
    }
    
    int victims = 0;
    for (int i = 1; i <= N; ++i) {
        if (!hasSnack[i]) {
            ++victims;
        }
    }
    
    cout << victims << endl;
    
    return 0;
}
