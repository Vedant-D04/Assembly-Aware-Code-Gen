#include <iostream>
#include <string>
using namespace std;

int main() {
    string S;
    cin >> S;
    int n = S.length();
    int changes = 0;
    
    for (int i = 0; i < n / 2; ++i) {
        if (S[i] != S[n - i - 1]) {
            ++changes;
        }
    }
    
    cout << changes << endl;
    return 0;
}
