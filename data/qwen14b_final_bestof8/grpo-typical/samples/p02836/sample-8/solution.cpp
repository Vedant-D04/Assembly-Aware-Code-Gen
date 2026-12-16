#include <bits/stdc++.h>
using namespace std;

int main() {
    string S;
    cin >> S;
    
    int hug = 0;
    int ssize = S.size();
    const int half_size = ssize / 2;
    
    // Use unrolled loop to reduce instruction count
    for (int i = 0; i < half_size; i += 8) {
        if (i + 7 < half_size) {
            hug += (S[i] != S[ssize - 1 - i]) + 
                   (S[i + 1] != S[ssize - 2 - i]) +
                   (S[i + 2] != S[ssize - 3 - i]) +
                   (S[i + 3] != S[ssize - 4 - i]) +
                   (S[i + 4] != S[ssize - 5 - i]) +
                   (S[i + 5] != S[ssize - 6 - i]) +
                   (S[i + 6] != S[ssize - 7 - i]) +
                   (S[i + 7] != S[ssize - 8 - i]);
        } else if (i + 6 < half_size) {
            hug += (S[i] != S[ssize - 1 - i]) + 
                   (S[i + 1] != S[ssize - 2 - i]) +
                   (S[i + 2] != S[ssize - 3 - i]) +
                   (S[i + 3] != S[ssize - 4 - i]) +
                   (S[i + 4] != S[ssize - 5 - i]) +
                   (S[i + 5] != S[ssize - 6 - i]) +
                   (S[i + 6] != S[ssize - 7 - i]);
        } else if (i + 5 < half_size) {
            hug += (S[i] != S[ssize - 1 - i]) + 
                   (S[i + 1] != S[ssize - 2 - i]) +
                   (S[i + 2] != S[ssize - 3 - i]) +
                   (S[i + 3] != S[ssize - 4 - i]) +
                   (S[i + 4] != S[ssize - 5 - i]) +
                   (S[i + 5] != S[ssize - 6 - i]);
        } else if (i + 4 < half_size) {
            hug += (S[i] != S[ssize - 1 - i]) + 
                   (S[i + 1] != S[ssize - 2 - i]) +
                   (S[i + 2] != S[ssize - 3 - i]) +
                   (S[i + 3] != S[ssize - 4 - i]);
        } else if (i + 3 < half_size) {
            hug += (S[i] != S[ssize - 1 - i]) + 
                   (S[i + 1] != S[ssize - 2 - i]) +
                   (S[i + 2] != S[ssize - 3 - i]);
        } else if (i + 2 < half_size) {
            hug += (S[i] != S[ssize - 1 - i]) + 
                   (S[i + 1] != S[ssize - 2 - i]);
        } else if (i + 1 < half_size) {
            hug += (S[i] != S[ssize - 1 - i]);
        }
    }
    
    cout << hug << '\n';
}
