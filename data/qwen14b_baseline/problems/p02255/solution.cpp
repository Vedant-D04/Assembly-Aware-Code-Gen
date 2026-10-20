#include <iostream>
#include <vector>
using namespace std;

void insertionSort(vector<int>& A) {
    int n = A.size();
    for (int i = 1; i < n; ++i) {
        int key = A[i];
        int j = i - 1;
        while (j >= 0 && A[j] > key) {
            A[j + 1] = A[j];
            --j;
        }
        A[j + 1] = key;
        
        // Print the intermediate result
        for (int k = 0; k < n; ++k) {
            cout << A[k] << (k < n - 1 ? " " : "");
        }
        cout << endl;
    }
}

int main() {
    int N;
    cin >> N;
    vector<int> A(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }
    
    // Print the initial state
    for (int i = 0; i < N; ++i) {
        cout << A[i] << (i < N - 1 ? " " : "");
    }
    cout << endl;
    
    insertionSort(A);
    
    return 0;
}
