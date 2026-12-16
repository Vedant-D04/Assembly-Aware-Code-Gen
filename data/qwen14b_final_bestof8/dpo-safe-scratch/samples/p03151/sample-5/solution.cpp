#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    
    vector<long long> A(N), B(N);
    for(int i = 0; i < N; ++i){
        cin >> A[i];
    }
    for(int i = 0; i < N; ++i){
        cin >> B[i];
    }
    
    long long sumA = accumulate(A.begin(), A.end(), 0LL);
    long long sumB = accumulate(B.begin(), B.end(), 0LL);
    
    if(sumA < sumB){
        cout << "-1\n";
        return 0;
    }
    
    vector<long long> diff(N);
    for(int i = 0; i < N; ++i){
        diff[i] = max(0LL, B[i] - A[i]);
    }
    
    sort(diff.begin(), diff.end());
    
    long long total_diff = sumA - sumB;
    int changes = 0;
    
    for(int i = N-1; i >= 0 && total_diff > 0; --i){
        if(diff[i] <= total_diff){
            total_diff -= diff[i];
            ++changes;
        } else {
            break;
        }
    }
    
    if(total_diff > 0){
        cout << "-1\n";
    } else {
        cout << changes << "\n";
    }
    
    return 0;
}
