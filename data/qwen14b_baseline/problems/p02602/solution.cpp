#include <iostream>
#include <vector>

using namespace std;

int main() {
    int N, K;
    cin >> N >> K;
    
    vector<long long> A(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }
    
    vector<long long> grades;
    long long product = 1;
    for (int i = 0; i < K - 1; ++i) {
        product *= A[i];
    }
    
    for (int i = K - 1; i < N; ++i) {
        product *= A[i];
        grades.push_back(product);
        if (i >= K) {
            product /= A[i - K + 1];
        }
    }
    
    for (int i = K; i < N; ++i) {
        if (grades[i] > grades[i - 1]) {
            cout << "Yes\n";
        } else {
            cout << "No\n";
        }
    }
    
    return 0;
}
