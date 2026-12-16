#include <bits/stdc++.h>
using namespace std;

int main() {
    string S;
    cin >> S;
    
    int hug = 0;
    int ssize = S.size();
    int mid = ssize / 2;
    
    for (int i = 0; i < mid; i += 2) {
        hug += (S[i] != S[ssize-1-i]);
        if (i + 1 < mid) {
            hug += (S[i+1] != S[ssize-2-i]);
        }
    }
    
    cout << hug << '\n';
}
