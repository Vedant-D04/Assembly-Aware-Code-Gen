#include <iostream>
#include <vector>
#include <string>

using namespace std;

bool isWellFormed(const string& s) {
    int balance = 0;
    for (char c : s) {
        if (c == '(') {
            balance++;
        } else if (c == ')') {
            balance--;
        }
        if (balance < 0) {
            return false;
        }
    }
    return balance == 0;
}

int main() {
    int q;
    cin >> q;
    string s;
    
    while (q--) {
        int p, n;
        char c;
        cin >> p >> c >> n;
        
        // Insert n occurrences of c at position p
        s.insert(p, string(n, c));
        
        // Check if the string is well-formed
        if (isWellFormed(s)) {
            cout << "Yes" << endl;
        } else {
            cout << "No" << endl;
        }
    }
    
    return 0;
}
