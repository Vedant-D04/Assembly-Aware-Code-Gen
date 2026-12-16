#include <iostream>
#include <string>

using namespace std;

inline bool isACGT(char c) {
    return c == 'A' || c == 'C' || c == 'G' || c == 'T';
}

int main() {
    string s;
    cin >> s;
    int maxLength = 0;
    int currentLength = 0;

    for (char c : s) {
        if (isACGT(c)) {
            currentLength++;
        } else {
            if (currentLength > maxLength) {
                maxLength = currentLength;
            }
            currentLength = 0;
        }
    }

    if (currentLength > maxLength) {
        maxLength = currentLength;
    }

    cout << maxLength << '\n';
    return 0;
}
