#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_map>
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
    
    long long ans = 0;
    
    // Use a map to store unique combinations
    unordered_map<string, int> seen;
    
    // Iterate through all possible combinations of upper, middle, and lower parts
    for (int i = 0; i < N; ++i) {
        for (int j = i + 1; j < N; ++j) {
            for (int k = j + 1; k < N; ++k) {
                if (B[j] > A[i] && C[k] > B[j]) {
                    string combination = to_string(A[i]) + "," + to_string(B[j]) + "," + to_string(C[k]);
                    if (!seen.count(combination)) {
                        seen[combination]++;
                        ans++;
                    }
                }
            }
        }
    }
    
    cout << ans << endl;
    
    return 0;
}
