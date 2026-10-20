#include <climits>
#include <numeric>
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, Q;
    cin >> N >> Q;
    
    vector<int> A(N);
    for(int i = 0; i < N; ++i) {
        cin >> A[i];
    }
    
    vector<int> X(Q);
    for(int i = 0; i < Q; ++i) {
        cin >> X[i];
    }
    
    // Precompute the indices of the cards in sorted order
    vector<int> indices(N);
    iota(indices.begin(), indices.end(), 0);
    sort(indices.begin(), indices.end(), [&](int i, int j) { return A[i] > A[j]; });
    
    // For each query, simulate the game
    for(int q = 0; q < Q; ++q) {
        int x = X[q];
        int takahashi_sum = 0;
        
        // Use two pointers to simulate the game
        int takahashi_ptr = 0;
        int aoki_ptr = 0;
        
        while(takahashi_ptr < N && aoki_ptr < N) {
            // Takahashi's turn
            int takahashi_card = A[indices[takahashi_ptr]];
            takahashi_sum += takahashi_card;
            takahashi_ptr++;
            
            // Aoki's turn
            int aoki_card = -1;
            int min_diff = INT_MAX;
            for(int i = aoki_ptr; i < N; ++i) {
                int diff = abs(A[indices[i]] - x);
                if(diff < min_diff || (diff == min_diff && A[indices[i]] < A[aoki_card])) {
                    min_diff = diff;
                    aoki_card = indices[i];
                }
            }
            aoki_ptr = aoki_card + 1;
        }
        
        cout << takahashi_sum << endl;
    }
    
    return 0;
}
