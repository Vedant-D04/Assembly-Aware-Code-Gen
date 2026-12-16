#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    while (true) {
        int N, K;
        cin >> N >> K;
        
        if (N == 0 && K == 0) break;
        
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
        
        // Create a matrix to represent the system of linear inequalities
        vector<vector<int>> A(N + K, vector<int>(K + 1, 0));
        
        // Fill the matrix with the blood requirements
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < K; ++j) {
                A[i][j] = -B[i][j];
            }
            A[i][K] = 0;
        }
        
        // Fill the matrix with the available blood amounts
        for (int j = 0; j < K; ++j) {
            A[N + j][j] = 1;
            A[N + j][K] = S[j];
        }
        
        // Apply Gaussian elimination to solve the system
        for (int i = 0; i < N + K; ++i) {
            // Find the pivot row
            int pivotRow = i;
            for (int r = i + 1; r < N + K; ++r) {
                if (abs(A[r][i]) > abs(A[pivotRow][i])) {
                    pivotRow = r;
                }
            }
            
            // Swap rows
            if (pivotRow != i) {
                swap(A[i], A[pivotRow]);
            }
            
            // Normalize the pivot row
            if (A[i][i] != 0) {
                for (int j = 0; j <= K; ++j) {
                    A[i][j] /= A[i][i];
                }
            }
            
            // Eliminate other rows
            for (int r = 0; r < N + K; ++r) {
                if (r != i) {
                    for (int j = 0; j <= K; ++j) {
                        A[r][j] -= A[r][i] * A[i][j];
                    }
                }
            }
        }
        
        // Check for feasibility
        bool feasible = true;
        for (int i = 0; i < N; ++i) {
            if (A[i][K] < 0) {
                feasible = false;
                break;
            }
        }
        
        cout << (feasible ? "Yes" : "No") << endl;
    }
    
    return 0;
}
