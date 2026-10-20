#include <iostream>
#include <string>
using namespace std;

int main() {
    int N;
    cin >> N;
    string A, B, C;
    cin >> A >> B >> C;
    
    int operations = 0;
    for(int i = 0; i < N; ++i) {
        if(A[i] != B[i] || A[i] != C[i] || B[i] != C[i]) {
            operations++;
        }
    }
    
    cout << operations << endl;
    return 0;
}
