#include <bits/stdc++.h>
using namespace std;

int main() {
    string S;
    cin >> S;
    
    int hug = 0;
    int ssize = S.size();
    
    // Simplified loop logic to minimize instructions
    for (int i = 0; i < ssize / 2; ++i) {
        hug += (S[i] != S[ssize - 1 - i]);
    }
    
    cout << hug << '\n';
}
