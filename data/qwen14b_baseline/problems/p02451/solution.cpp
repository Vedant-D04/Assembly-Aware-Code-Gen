#include <iostream>
#include <vector>

using namespace std;

int binarySearch(const vector<int>& A, int k) {
    int left = 0;
    int right = A.size() - 1;
    
    while (left <= right) {
        int mid = left + (right - left) / 2;
        
        if (A[mid] == k) {
            return 1;
        } else if (A[mid] < k) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    
    return 0;
}

int main() {
    int n;
    cin >> n;
    
    vector<int> A(n);
    for (int i = 0; i < n; ++i) {
        cin >> A[i];
    }
    
    int q;
    cin >> q;
    
    for (int i = 0; i < q; ++i) {
        int k;
        cin >> k;
        cout << binarySearch(A, k) << endl;
    }
    
    return 0;
}
