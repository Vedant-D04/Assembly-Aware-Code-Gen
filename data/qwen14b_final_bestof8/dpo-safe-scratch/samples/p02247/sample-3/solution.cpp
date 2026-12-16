#include <iostream>
#include <string>

using namespace std;

int main() {
    string T, P;
    cin >> T >> P;
    
    int n = T.size();
    int m = P.size();
    
    for (int i = 0; i <= n - m; ++i) {
        bool found = true;
        for (int j = 0; j < m; ++j) {
            if (T[i + j] != P[j]) {
                found = false;
                break;
            }
        }
        if (found) {
            cout << i << endl;
        }
    }
    
    return 0;
}
