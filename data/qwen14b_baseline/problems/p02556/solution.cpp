#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    
    vector<int> x(N), y(N);
    
    for(int i = 0; i < N; ++i) {
        cin >> x[i] >> y[i];
    }
    
    // Find the minimum and maximum x and y coordinates
    int minX = *min_element(x.begin(), x.end());
    int maxX = *max_element(x.begin(), x.end());
    int minY = *min_element(y.begin(), y.end());
    int maxY = *max_element(y.begin(), y.end());
    
    // The maximum Manhattan distance will be the sum of the differences
    // between the maximum and minimum x and y coordinates
    int maxDistance = (maxX - minX) + (maxY - minY);
    
    cout << maxDistance << endl;
    
    return 0;
}
