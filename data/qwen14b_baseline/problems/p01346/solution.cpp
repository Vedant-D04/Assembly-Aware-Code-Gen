#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

int main() {
    int N, L, M, R;
    cin >> N >> L >> M >> R;
    
    vector<int> weights(N);
    for (int i = 0; i < N; ++i) {
        cin >> weights[i];
    }
    
    double left = -L / 2.0 + R;
    double right = L / 2.0 - R;
    
    double total_weight = 0.0;
    
    for (int i = 0; i < N; ++i) {
        total_weight += weights[i];
        
        if (total_weight > M) {
            cout << "No" << endl;
            return 0;
        }
        
        if (i % 2 == 0) {
            if (left + weights[i] > right) {
                cout << "No" << endl;
                return 0;
            }
            left += weights[i];
        } else {
            if (right - weights[i] < left) {
                cout << "No" << endl;
                return 0;
            }
            right -= weights[i];
        }
    }
    
    cout << "Yes" << endl;
    return 0;
}
