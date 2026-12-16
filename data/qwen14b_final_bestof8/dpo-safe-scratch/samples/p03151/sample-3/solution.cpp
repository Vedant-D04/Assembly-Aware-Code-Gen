#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    
    vector<long long> A(N);
    vector<long long> B(N);
    
    for(int i=0; i<N; ++i){
        cin >> A[i];
    }
    
    for(int i=0; i<N; ++i){
        cin >> B[i];
    }
    
    // Calculate the difference needed and the total readiness
    long long diff = 0;
    long long totalReadiness = 0;
    
    for(int i=0; i<N; ++i){
        if(A[i] < B[i]){
            diff += B[i] - A[i];
        }
        totalReadiness += A[i];
    }
    
    // Check if it's possible to adjust the readiness
    if(diff > totalReadiness){
        cout << -1 << endl;
        return 0;
    }
    
    // Sort B in descending order
    sort(B.begin(), B.end(), greater<long long>());
    
    int changes = 0;
    for(int i=0; i<N && diff > 0; ++i){
        if(B[i] > A[i]){
            long long need = min(diff, B[i] - A[i]);
            diff -= need;
            changes++;
        }
    }
    
    cout << changes << endl;
    
    return 0;
}
