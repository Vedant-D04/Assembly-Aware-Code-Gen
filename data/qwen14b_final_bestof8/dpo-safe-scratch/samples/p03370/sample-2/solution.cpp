#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, X;
    cin >> N >> X;
    
    vector<int> m(N);
    for(int i = 0; i < N; ++i) {
        cin >> m[i];
    }
    
    // Sort the array in ascending order
    sort(m.begin(), m.end());
    
    // First, make one of each type
    int totalMotoUsed = 0;
    for(int i = 0; i < N; ++i) {
        totalMotoUsed += m[i];
    }
    
    // Remaining Moto
    int remainingMoto = X - totalMotoUsed;
    
    // Greedily add more of the cheapest doughnut
    int additionalDoughnuts = remainingMoto / m[0];
    
    // Total doughnuts
    int totalDoughnuts = N + additionalDoughnuts;
    
    cout << totalDoughnuts << endl;
    
    return 0;
}
