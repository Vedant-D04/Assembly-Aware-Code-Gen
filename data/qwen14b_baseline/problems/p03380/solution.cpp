#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }
    
    // Sort the array to easily find the maximum combination
    sort(a.begin(), a.end());
    
    // The maximum combination will be between the largest and the second largest element
    int ai = a[n-1];
    int aj = a[n-2];
    
    cout << ai << " " << aj << endl;
    
    return 0;
}
