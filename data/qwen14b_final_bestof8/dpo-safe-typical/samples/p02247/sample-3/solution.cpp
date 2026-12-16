#include <iostream>
using namespace std;

int main(){
    string T, P;
    cin >> T >> P;
    int n = T.size(), m = P.size();
    if (m > n) return 0;
    for (int i = 0; i <= n - m; ++i){
        bool isMatch = true;
        for (int j = 0; j < m; ++j)
            if (T[i + j] != P[j]) {
                isMatch = false;
                break;
            }
        if (isMatch) cout << i << '\n';
    }
}
