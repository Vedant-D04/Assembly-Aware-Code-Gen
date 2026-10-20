#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    long long x;
    cin >> N >> x;
    
    vector<long long> a(N);
    for(int i = 0; i < N; ++i) {
        cin >> a[i];
    }
    
    // Sort the array to try to satisfy the smallest requests first
    sort(a.begin(), a.end());
    
    int happy_children = 0;
    for(int i = 0; i < N; ++i) {
        if(x >= a[i]) {
            x -= a[i];
            happy_children++;
        } else {
            break;
        }
    }
    
    cout << happy_children << endl;
    
    return 0;
}
