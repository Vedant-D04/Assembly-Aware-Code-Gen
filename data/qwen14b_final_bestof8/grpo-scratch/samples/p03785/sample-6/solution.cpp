#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, C, K;
    cin >> N >> C >> K;
    
    vector<int> T(N);
    for(int i = 0; i < N; ++i) {
        cin >> T[i];
    }
    
    sort(T.begin(), T.end());
    
    int buses = 0;
    int current_bus_capacity = 0;
    int last_departure_time = 0;
    
    for(int i = 0; i < N; ++i) {
        if(current_bus_capacity == 0 || T[i] > last_departure_time) {
            // Start a new bus
            buses++;
            current_bus_capacity = C - 1;
            last_departure_time = T[i] + K;
        } else {
            // Add passenger to the current bus
            current_bus_capacity--;
        }
    }
    
    cout << buses << endl;
    
    return 0;
}
