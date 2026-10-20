#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>

using namespace std;

bool are_coprime(int a, int b) {
    return gcd(a, b) == 1;
}

vector<int> optimal_sequence(vector<int>& A) {
    int N = A.size();
    vector<int> result(N);
    
    // Sort the array to start with the smallest possible arrangement
    sort(A.begin(), A.end());
    
    // Place the largest element at the first position
    result[0] = A.back();
    A.pop_back();
    
    // Fill the rest of the positions
    for (int i = 1; i < N; ++i) {
        if (i % 2 == 1) {
            // Place the largest remaining element at odd positions
            result[i] = A.back();
        } else {
            // Place the smallest remaining element at even positions
            result[i] = A.front();
            A.erase(A.begin());
        }
    }
    
    return result;
}

int main() {
    int N;
    cin >> N;
    vector<int> A(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }
    
    vector<int> result = optimal_sequence(A);
    
    for (int num : result) {
        cout << num << " ";
    }
    cout << endl;
    
    return 0;
}
