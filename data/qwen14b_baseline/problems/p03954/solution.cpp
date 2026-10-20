#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    
    vector<int> a(2 * N - 1);
    for (int i = 0; i < 2 * N - 1; ++i) {
        cin >> a[i];
    }
    
    // Create a sorted version of the last row
    vector<int> sorted_a = a;
    sort(sorted_a.begin(), sorted_a.end());
    
    // The median of the sorted array is the middle element
    int median = sorted_a[N - 1];
    
    // The value at the top of the pyramid is the median of the last row
    cout << median << endl;
    
    return 0;
}
