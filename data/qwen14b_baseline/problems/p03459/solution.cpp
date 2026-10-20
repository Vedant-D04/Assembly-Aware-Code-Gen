#include <iostream>
#include <vector>
using namespace std;

int main() {
    int N;
    cin >> N;
    
    vector<int> t(N + 1);
    vector<int> x(N + 1);
    vector<int> y(N + 1);
    
    t[0] = 0;
    x[0] = 0;
    y[0] = 0;
    
    for (int i = 1; i <= N; ++i) {
        cin >> t[i] >> x[i] >> y[i];
    }
    
    bool can_travel = true;
    
    for (int i = 1; i <= N; ++i) {
        int dt = t[i] - t[i - 1];
        int dx = abs(x[i] - x[i - 1]);
        int dy = abs(y[i] - y[i - 1]);
        
        if (dt < dx + dy || (dt - dx - dy) % 2 != 0) {
            can_travel = false;
            break;
        }
    }
    
    if (can_travel) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }
    
    return 0;
}
