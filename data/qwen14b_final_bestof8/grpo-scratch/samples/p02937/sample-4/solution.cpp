#include <iostream>
#include <string>
using namespace std;

int main() {
    string s, t;
    cin >> s >> t;

    long long pos = 0; // Position in t
    long long index = 0; // Position in the concatenated string s'

    while (pos < t.size()) {
        bool found = false;
        for (char c : s) {
            if (c == t[pos]) {
                pos++;
                found = true;
                break;
            }
        }
        if (!found) {
            cout << "-1\n";
            return 0;
        }
        index++;
    }

    cout << index << "\n";
    return 0;
}
