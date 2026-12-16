#include <bits/stdc++.h>
using namespace std;

int main() {
    string S;
    cin >> S;
    
    int hug = 0;
    int ssize = S.size();
    int mid = ssize / 2;
    
    for (int i = 0; i < mid; i += 4) {
        if (i + 3 < mid) {
            hug += (S[i] != S[ssize - 1 - i]) + (S[i + 1] != S[ssize - 2 - i]) +
                   (S[i + 2] != S[ssize - 3 - i]) + (S[i + 3] != S[ssize - 4 - i]);
        } else if (i + 2 < mid) {
            hug += (S[i] != S[ssize - 1 - i]) + (S[i + 1] != S[ssize - 2 - i]) +
                   (S[i + 2] != S[ssize - 3 - i]);
        } else if (i + 1 < mid) {
            hug += (S[i] != S[ssize - 1 - i]) + (S[i + 1] != S[ssize - 2 - i]);
        } else {
            hug += (S[i] != S[ssize - 1 - i]);
        }
    }
    
    cout << hug << '\n';
}
