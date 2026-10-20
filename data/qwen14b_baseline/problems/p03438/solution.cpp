#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    
    vector<int> a(N);
    vector<int> b(N);
    
    for(int i = 0; i < N; ++i) {
        cin >> a[i];
    }
    
    for(int i = 0; i < N; ++i) {
        cin >> b[i];
    }
    
    // Sort both arrays
    sort(a.begin(), a.end());
    sort(b.begin(), b.end());
    
    // Check if we can make a equal to b
    bool can_make_equal = true;
    for(int i = 0; i < N; ++i) {
        if(a[i] + 2 * (N - i - 1) < b[i]) {
            can_make_equal = false;
            break;
        }
    }
    
    if(can_make_equal) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }
    
    return 0;
}
