#include <iostream>
#include <string>
using namespace std;

bool isValid(char c) {
    return c == 'A' || c == 'C' || c == 'G' || c == 'T';
}

int main() {
    string S;
    cin >> S;
    int maxLength = 0;
    int currentLength = 0;

    for (char c : S) {
        if (isValid(c)) {
            currentLength++;
            maxLength = max(maxLength, currentLength);
        } else {
            currentLength = 0;
        }
    }

    cout << maxLength << endl;
    return 0;
}
