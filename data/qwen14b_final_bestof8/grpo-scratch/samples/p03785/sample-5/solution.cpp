#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, C, K;
    cin >> N >> C >> K;
    
    vector<int> T(N);
    for (int i = 0; i < N; ++i) {
        cin >> T[i];
    }
    
    sort(T.begin(), T.end());
    
    int buses = 0;
    int current_bus_capacity = 0;
    int first_passenger_in_bus = 0;
    
    for (int i = 0; i < N; ++i) {
        if (current_bus_capacity == 0 || T[i] > T[first_passenger_in_bus] + K) {
            // Start a new bus
            ++buses;
            current_bus_capacity = C;
            first_passenger_in_bus = i;
        }
        --current_bus_capacity;
    }
    
    cout << buses << endl;
    
    return 0;
}
