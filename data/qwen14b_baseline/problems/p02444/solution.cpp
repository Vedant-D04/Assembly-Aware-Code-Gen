#include <iostream>
#include <vector>

using namespace std;

void rotate(vector<int>& A, int b, int m, int e) {
    int len = e - b;
    vector<int> temp(len);
    
    for (int k = 0; k < len; ++k) {
        temp[k] = A[b + k];
    }
    
    for (int k = 0; k < len; ++k) {
        A[b + ((k + (e - m)) % len)] = temp[k];
    }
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
        int b, m, e;
        cin >> b >> m >> e;
        rotate(A, b, m, e);
    }
    
    for (int i = 0; i < n; ++i) {
        cout << A[i];
        if (i < n - 1) {
            cout << " ";
        }
    }
    cout << endl;
    
    return 0;
}
