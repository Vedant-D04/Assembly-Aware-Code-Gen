#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    
    vector<vector<int>> A(N, vector<int>(M));
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < M; ++j) {
            cin >> A[i][j];
        }
    }
    
    // Initialize the answer to a large value
    int ans = N;
    
    // Try all subsets of sports
    for (int mask = 1; mask < (1 << M); ++mask) {
        vector<int> count(M + 1, 0);
        for (int i = 0; i < N; ++i) {
            int best_sport = -1;
            for (int j = 0; j < M; ++j) {
                if (mask & (1 << j)) {
                    if (best_sport == -1 || A[i][j] < A[i][best_sport]) {
                        best_sport = j;
                    }
                }
            }
            if (best_sport != -1) {
                count[A[i][best_sport]]++;
            }
        }
        int max_count = *max_element(count.begin(), count.end());
        ans = min(ans, max_count);
    }
    
    cout << ans << endl;
    return 0;
}
