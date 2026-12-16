#include <iostream>
#include <string>
using namespace std;

int main() {
    int N;
    cin >> N;
    string s;
    cin >> s;

    string t(N, ' ');
    
    // Try assigning sheep to the first animal
    t[0] = 'S';
    for (int i = 1; i < N; ++i) {
        if (s[i-1] == 'o') {
            // If the answer is 'o', neighbors must be the same
            if (t[i-1] == 'S') t[i] = 'S';
            else t[i] = 'W';
        } else {
            // If the answer is 'x', neighbors must be different
            if (t[i-1] == 'S') t[i] = 'W';
            else t[i] = 'S';
        }
    }
    
    // Check consistency for the last animal with the first
    if (s[N-1] == 'o') {
        if (t[0] != t[N-1]) {
            cout << "-1" << endl;
            return 0;
        }
    } else {
        if (t[0] == t[N-1]) {
            cout << "-1" << endl;
            return 0;
        }
    }

    // If we reach here, we found a valid assignment
    cout << t << endl;
    return 0;
}
