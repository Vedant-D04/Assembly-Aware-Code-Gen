#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> w(n);
    for (int i = 0; i < n; ++i) {
        cin >> w[i];
    }
    
    // Sort the array
    sort(w.begin(), w.end());
    
    int min_cost = 0;
    // Calculate the minimal cost to sort the array
    for (int i = 0; i < n / 2; ++i) {
        min_cost += w[i] + w[n - 1 - i];
    }
    
    cout << min_cost << endl;
    
    return 0;
}
