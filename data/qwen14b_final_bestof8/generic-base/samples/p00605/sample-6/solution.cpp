#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, K;
    while (cin >> N >> K && !(N == 0 && K == 0)) {
        vector<int> S(K);
        for (int i = 0; i < K; ++i) {
            cin >> S[i];
        }
        
        vector<vector<int>> B(N, vector<int>(K));
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < K; ++j) {
                cin >> B[i][j];
            }
        }
        
        bool possible = true;
        for (int j = 0; j < K; ++j) {
            int total_needed = 0;
            for (int i = 0; i < N; ++i) {
                total_needed += B[i][j];
            }
            if (total_needed > S[j]) {
                possible = false;
                break;
            }
        }
        
        cout << (possible ? "Yes\n" : "No\n");
    }
    return 0;
}
