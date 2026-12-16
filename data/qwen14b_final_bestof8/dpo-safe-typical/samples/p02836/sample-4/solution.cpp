#include <bits/stdc++.h>
using namespace std;

int main() {
    string S;
    cin >> S;
    
    int hug = 0;
    int ssize = S.size();
    
    // Loop through the first half of the string
    for (int i = 0; i < ssize / 2; ++i) {
        // If characters at symmetric positions are different, increment hug
        hug += (S[i] != S[ssize - 1 - i]);
    }
    
    cout << hug << '\n';
}
