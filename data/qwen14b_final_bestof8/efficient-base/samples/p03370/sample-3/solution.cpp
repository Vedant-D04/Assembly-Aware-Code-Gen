#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, X;
    cin >> N >> X;
    vector<int> m(N);
    for(auto &mi : m) cin >> mi;
    
    // Sort the doughnut requirements in ascending order
    sort(m.begin(), m.end());
    
    // Calculate the minimum Moto required to make at least one of each type
    int min_required = 0;
    for(int i = 0; i < N; ++i) {
        min_required += m[i];
    }
    
    // Calculate the remaining Moto after making at least one of each type
    X -= min_required;
    
    // Initialize the result with the minimum number of doughnuts (one of each type)
    int result = N;
    
    // Try to maximize the number of additional doughnuts
    for(int i = 0; i < N; ++i) {
        if(X >= m[i]) {
            result += X / m[i];
            X %= m[i];
        }
    }
    
    cout << result << '\n';
    return 0;
}
