#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MOD = 1e9 + 7;

int main() {
    int N;
    cin >> N;
    
    vector<int> T(N);
    vector<int> A(N);
    
    for(int &t : T) cin >> t;
    for(int &a : A) cin >> a;
    
    // Check for contradictions
    if(T[N-1] > A[0]) {
        cout << 0 << endl;
        return 0;
    }
    
    // Calculate the number of valid sequences
    long long result = 1;
    int min_height = T[0];
    
    for(int i = 1; i < N; ++i) {
        if(T[i] < min_height) {
            cout << 0 << endl;
            return 0;
        }
        min_height = max(min_height, T[i]);
        
        if(A[i] < min_height) {
            cout << 0 << endl;
            return 0;
        }
        
        int diff = min(T[i], A[i]) - min_height + 1;
        result = (result * diff) % MOD;
    }
    
    cout << result << endl;
    return 0;
}
