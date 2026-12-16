#include <bits/stdc++.h>
using namespace std;

int main() {
    long long L, N;
    cin >> L >> N;
    vector<long long> X(N);
    for(auto &x : X) cin >> x;
    
    sort(X.begin(), X.end());
    
    long long max_distance = 0;
    long long current_position = 0;
    bool burned[N] = {false};
    
    auto burn_tree = [&](int idx) {
        burned[idx] = true;
        long long distance = abs(X[idx] - current_position);
        if(distance == 0) return;
        max_distance += distance;
        current_position = X[idx];
    };
    
    int left = 0, right = N - 1;
    while(left <= right) {
        if(!burned[left]) {
            burn_tree(left);
            left++;
        } else if(!burned[right]) {
            burn_tree(right);
            right--;
        } else {
            break;
        }
    }
    
    cout << max_distance << endl;
    return 0;
}
