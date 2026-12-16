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
    
    // Calculate the minimum Moto needed to make one of each type
    int min_needed = 0;
    for(int i = 0; i < N; ++i) {
        min_needed += m[i];
    }
    
    // Subtract the minimum needed from the total Moto
    X -= min_needed;
    
    // Now we need to maximize the number of additional doughnuts
    // We can do this by making as many of the cheapest doughnuts as possible
    int max_additional = X / m[0];
    
    // The total number of doughnuts is the minimum needed plus the additional ones
    cout << N + max_additional << endl;
    
    return 0;
}
