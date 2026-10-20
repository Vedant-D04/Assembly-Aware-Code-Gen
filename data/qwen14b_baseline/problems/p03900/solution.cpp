#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    
    vector<int> A(N);
    for(int i = 0; i < N; ++i) {
        cin >> A[i];
    }
    
    string S;
    cin >> S;
    
    for(int i = 0; i < N - 1; ++i) {
        vector<int> B;
        if(S[i] == 'M') {
            for(int j = 0; j < N - i - 1; ++j) {
                B.push_back(max(A[j], A[j + 1]));
            }
        } else {
            for(int j = 0; j < N - i - 1; ++j) {
                B.push_back(min(A[j], A[j + 1]));
            }
        }
        A = B;
    }
    
    cout << A[0] << endl;
    
    return 0;
}
