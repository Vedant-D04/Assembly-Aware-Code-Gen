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
    
    // Calculate the minimum Moto needed to make at least one of each type
    int min_needed = 0;
    for(int i = 0; i < N; ++i) {
        min_needed += m[i];
    }
    
    // Subtract the minimum needed from X to get the remaining Moto
    X -= min_needed;
    
    // Sort the doughnuts by the amount of Moto needed in ascending order
    sort(m.begin(), m.end());
    
    // Try to maximize the number of additional doughnuts
    int max_doughnuts = N; // Start with one of each type
    for(int i = 0; i < N; ++i) {
        // Calculate how many more doughnuts of type i can be made with the remaining Moto
        int additional = X / m[i];
        max_doughnuts += additional;
        
        // Subtract the Moto used for these additional doughnuts
        X -= additional * m[i];
    }
    
    cout << max_doughnuts << '\n';
    return 0;
}
