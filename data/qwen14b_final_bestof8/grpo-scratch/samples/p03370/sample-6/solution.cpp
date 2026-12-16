#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, X;
    cin >> N >> X;
    
    vector<int> mi(N);
    int sum_mi = 0;
    for (int i = 0; i < N; ++i) {
        cin >> mi[i];
        sum_mi += mi[i];
    }
    
    // First, make one of each type
    int remaining_X = X - sum_mi;
    int total_doughnuts = N;
    
    // Now, we need to distribute the remaining Moto to maximize the number of doughnuts
    // We sort the doughnuts by their mi values in ascending order
    sort(mi.begin(), mi.end());
    
    // Try to add more doughnuts starting from the smallest mi value
    for (int i = 0; i < N; ++i) {
        int additional_doughnuts = remaining_X / mi[i];
        total_doughnuts += additional_doughnuts;
        remaining_X -= additional_doughnuts * mi[i];
    }
    
    cout << total_doughnuts << endl;
    
    return 0;
}
