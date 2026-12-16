#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_set>
#include <string>

using namespace std;

int main() {
    int N;
    cin >> N;
    
    vector<int> A(N), B(N), C(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i] >> B[i] >> C[i];
    }
    
    // Sort the arrays to make it easier to count unique combinations
    sort(A.begin(), A.end());
    sort(B.begin(), B.end());
    sort(C.begin(), C.end());
    
    // Use a set to store unique combinations
    unordered_set<string> seen;
    
    // Iterate through all possible combinations of upper, middle, and lower parts
    for (int i = 0; i < N; ++i) {
        for (int j = i + 1; j < N; ++j) {
            for (int k = j + 1; k < N; ++k) {
                if (B[j] > A[i] && C[k] > B[j]) {
                    string combination = to_string(A[i]) + "," + to_string(B[j]) + "," + to_string(C[k]);
                    seen.insert(combination);
                }
            }
        }
    }
    
    cout << seen.size() << endl;
    
    return 0;
}
