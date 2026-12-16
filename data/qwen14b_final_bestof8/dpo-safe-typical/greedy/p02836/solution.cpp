#include <bits/stdc++.h>
using namespace std;

int main() {
    string S;
    cin >> S;
    
    int hug = 0;
    int ssize = S.size();
    int half_size = ssize >> 1; // Equivalent to ssize / 2 using bitwise shift
    
    for (int i = 0; i < half_size; i += 2) {
        if (S[i] != S[ssize - 1 - i]) {
            hug++;
        }
        if (i + 1 < half_size && S[i + 1] != S[ssize - 2 - i]) {
            hug++;
        }
    }
    
    if (ssize & 1 && S[half_size] != S[half_size]) {
        hug++;
    }
    
    cout << hug << '\n';
}
