#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, M, X;
    cin >> N >> M >> X;
    
    vector<int> toll_gates(M);
    for (int i = 0; i < M; ++i) {
        cin >> toll_gates[i];
    }
    
    // Sort the toll gates to make it easier to find the nearest one
    sort(toll_gates.begin(), toll_gates.end());
    
    // Calculate the distance to the nearest toll gate on the left and right
    int left_distance = X;
    int right_distance = N - X;
    
    int min_cost = 0;
    
    // Check if there is a toll gate between X and 0
    auto it_left = lower_bound(toll_gates.begin(), toll_gates.end(), X);
    if (it_left != toll_gates.begin()) {
        --it_left;
        min_cost += 1; // Cost to pass through the nearest toll gate on the left
    }
    
    // Check if there is a toll gate between X and N
    auto it_right = upper_bound(toll_gates.begin(), toll_gates.end(), X);
    if (it_right != toll_gates.end()) {
        min_cost += 1; // Cost to pass through the nearest toll gate on the right
    }
    
    cout << min_cost << endl;
    
    return 0;
}
