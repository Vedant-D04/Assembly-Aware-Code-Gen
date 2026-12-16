#include <iostream>
#include <string>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string S;
    cin >> S;

    int maxLength = 0;
    int currentLength = 0;

    for (char c : S) {
        if (c == 'A' || c == 'C' || c == 'G' || c == 'T') {
            currentLength++;
            maxLength = max(maxLength, currentLength);
        } else {
            currentLength = 0;
        }
    }

    cout << maxLength << '\n';

    return 0;
}
